#include "../cub.h"

int get_the_vue(char **map,int i, int j)
{
    if (!map)
        return (1);
    if (map[i][j] == 'S')
        return (g_game()->info.vue = SOUTH, 0);
    if (map[i][j] == 'N')
        return(g_game()->info.vue = NORTH, 0);
    if (map[i][j] == 'W')
        return (g_game()->info.vue = WEST, 0);
    if (map[i][j] == 'E')
        return (g_game()->info.vue = EAST, 0);
    return (1);
}

void	find_player_position(char **map)
{
	int	i;
	int	j;


	i = 0;
	j = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'N' || 
                        map[i][j] == 'W' || map[i][j] == 'S' || 
                        map[i][j] == 'E')
			{
				g_game()->info.px = j + 0.5;
				g_game()->info.py = i + 0.5;
				return ;
			}
			j++;
		}
		i++;
	}
}

void draw(int x,int start,int end,int color)
{
	while(start < end)
	{
		pixel_put(x,start,color);
		start++;
	}
}

void load_gun_texture()
{
    int bpp;
    int size_line;
    int endian;

    g_game()->gun_img = mlx_xpm_file_to_image(g_game()->mlx, "textures/tile000.xpm", 
                                             &g_game()->gun_width, &g_game()->gun_height);
    if (!g_game()->gun_img)
		error("Error\nCould not load gun texture\n");
    g_game()->gun_pixels = (int *)mlx_get_data_addr(g_game()->gun_img, &bpp, &size_line, &endian);
    g_game()->gun_scale = 2.0;
    int scaled_width = g_game()->gun_width * g_game()->gun_scale;
    int scaled_height = g_game()->gun_height * g_game()->gun_scale;
    g_game()->gun_x = (WIDTH - scaled_width) / 2;
    g_game()->gun_y = HEIGHT - scaled_height;
}
void load_texture(t_texture *tex, char *path)
{
    int bpp;
	int size_line;
	int endian;

    if (!path)
        error("Error\ntexture path is NULL\n");
    tex->img = mlx_xpm_file_to_image(g_game()->mlx, path, &tex->width, &tex->height);
    if (!tex->img)
	{
        printf("Error\nFailed to load texture: %s\n", path);
		gc_collect();
        exit(10);
	}
    tex->pixels = (int *)mlx_get_data_addr(tex->img, &bpp, &size_line, &endian);
}

void	determine_texture(int *tex_num)
{
	if (g_game()->info.side == 0)
	{
		if (g_game()->info.raydirx > 0)
			*tex_num = 2;  // EAST
		else
			*tex_num = 3;  // WEST
	}
	else
	{
		if (g_game()->info.raydiry > 0)
			*tex_num = 1;  // SOUTH  
		else
			*tex_num = 0;  // NORTH
	}
}

void	draw_wall_texture(t_texture_params *params, t_texture *tex, int tex_x)
{
	double	tex_pos;
	double	y;
	double	step;
	int		tex_y;

	step = tex->height / params->line_height;
	tex_pos = 0.0;
	y = params->draw_start;
	if (tex_x < 0 || tex_x >= tex->width)
		return;
	while (y < params->draw_end)
	{
		tex_y = (int)tex_pos;
		if (tex_y < 0)
			tex_y = 0;
		if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		tex_pos += step;
		pixel_put(params->i, y, tex->pixels[tex_y * tex->width + tex_x]);
		y++;
	}
}

void	draw_floor_ceiling(t_texture_params *params)
{
	double	k;
	double	f;

	k = params->draw_end;
	f = 0.0;
	while (k < HEIGHT)
	{
		pixel_put(params->i, k, content()->floor_color);
		k++;
	}
	while (f < params->draw_start)
	{
		pixel_put(params->i, f, content()->ceiling_color);
		f++;
	}
}

void	calculate_wall_x(double prep_dist, t_texture *tex, int *tex_x)
{
	double	wall_x;

	if (g_game()->info.side == 0)
		wall_x = g_game()->info.py + prep_dist * g_game()->info.raydiry;
	else
		wall_x = g_game()->info.px + prep_dist * g_game()->info.raydirx;
	wall_x -= floor(wall_x);
	*tex_x = (int)(wall_x * tex->width);
}

void	add_textures(t_texture_params *params)
{
	int			tex_num;
	t_texture	*tex;
	int			tex_x;

	determine_texture(&tex_num);
	tex = &g_game()->textures[tex_num];
	calculate_wall_x(params->prep_dist, tex, &tex_x);
	draw_wall_texture(params, tex, tex_x);
	draw_floor_ceiling(params);
}

void	calculate_line_height(double *line_height, double *draw_start,
			double *draw_end)
{
	double	perp_dist;
	double	angle_diff;
	double	corrected_dist;

	if (g_game()->info.side == 0)
		perp_dist = (g_game()->info.sideDistx - g_game()->info.delta_x);
	else
		perp_dist = (g_game()->info.sideDisty - g_game()->info.delta_y);
	angle_diff = (g_game()->info.ray_angle - g_game()->info.angle)
		* (M_PI / 180);
	corrected_dist = perp_dist * cos(angle_diff);
	*line_height = HEIGHT / corrected_dist;
	*draw_start = -*line_height / 2 + HEIGHT / 2;
	*draw_end = *line_height / 2 + HEIGHT / 2;
	// if (*draw_start < 0)
	// 	*draw_start = 0;
	if (*draw_end >= HEIGHT)
		*draw_end = HEIGHT - 1;
}

void	draw_wall(int i)
{
	double			line_height;
	double			draw_start;
	double			draw_end;
	t_texture_params	params;

	if (g_game()->info.side == 0)
		params.prep_dist = (g_game()->info.sideDistx - g_game()->info.delta_x);
	else
		params.prep_dist = (g_game()->info.sideDisty - g_game()->info.delta_y);
	calculate_line_height(&line_height, &draw_start, &draw_end);
	params.i = i;
	params.line_height = line_height;
	params.draw_start = draw_start;
	params.draw_end = draw_end;
	add_textures(&params);
}

void	draw_gun_pixel(int screen_x, int screen_y)
{
	int	orig_x;
	int	orig_y;
	int	color;
	int	coords[2];

	orig_x = screen_x / g_game()->gun_scale;
	orig_y = screen_y / g_game()->gun_scale;
	if (orig_x < g_game()->gun_width && orig_y < g_game()->gun_height)
	{
		color = g_game()->gun_pixels[orig_y * g_game()->gun_width + orig_x];
		if ((color & 0x00FFFFFF) != 0)
		{
			coords[0] = g_game()->gun_x + screen_x;
			coords[1] = g_game()->gun_y + screen_y;
			if (coords[0] >= 0 && coords[0] < WIDTH && coords[1] >= 0 && coords[1] < HEIGHT)
			{
				pixel_put(coords[0], coords[1], color);
			}
		}
	}
}

void	draw_gun_column(int screen_y, int scaled_width)
{
	int	screen_x;

	screen_x = 0;
	while (screen_x < scaled_width)
	{
		draw_gun_pixel(screen_x, screen_y);
		screen_x++;
	}
}

void	draw_gun(void)
{
	int	scaled_width;
	int	scaled_height;
	int	screen_y;

	scaled_width = g_game()->gun_width * g_game()->gun_scale;
	scaled_height = g_game()->gun_height * g_game()->gun_scale;
	screen_y = 0;
	while (screen_y < scaled_height)
	{
		draw_gun_column(screen_y, scaled_width);
		screen_y++;
	}
}

void	side_step()
{
	if (g_game()->info.raydirx < 0)
	{
		g_game()->info.step_x = -1;
		g_game()->info.sideDistx = (g_game()->info.px - g_game()->info.mapX) * g_game()->info.delta_x;
	}
	else
	{
		g_game()->info.step_x = 1;
		g_game()->info.sideDistx = (g_game()->info.mapX + 1.0 - g_game()->info.px) * g_game()->info.delta_x;
	}

	if (g_game()->info.raydiry < 0)
	{
		g_game()->info.step_y = -1;
		g_game()->info.sideDisty = (g_game()->info.py - g_game()->info.mapY) * g_game()->info.delta_y;
	}
	else
	{
		g_game()->info.step_y = 1;
		g_game()->info.sideDisty = (g_game()->info.mapY + 1.0 - g_game()->info.py) * g_game()->info.delta_y;
	}

}

void draw_square(int x, int y, int color)
{
    int i, j;
    for (i = 0; i < MINIMAP_SCALE; i++)
    {
        for (j = 0; j < MINIMAP_SCALE; j++)
        {
            pixel_put(x + j, y + i, color);
        }
    }
}

void	get_map_size(int *height, int *width)
{
	*height = 0;
	*width = 0;
	while (content()->map[*height] != NULL)
		(*height)++;
	if (*height > 0)
		while (content()->map[0][*width] != '\0')
			(*width)++;
}

void	draw_minimap_cell(int map_x, int map_y, t_minimap *mini)
{
	int	screen_x;
	int	screen_y;

	if (map_y >= 0 && map_y < mini->map_height && map_x >= 0 && map_x < mini->map_width)
	{
		screen_x = mini->center_x + (map_x - mini->player_x) * MINIMAP_SCALE;
		screen_y = mini->center_y + (map_y - mini->player_y) * MINIMAP_SCALE;
		if (content()->map[map_y][map_x] == '1')
			draw_square(screen_x, screen_y, 0xFFFFFF);
		else if (content()->map[map_y][map_x] == '0' || content()->map[map_y][map_x] == 'N'
			|| content()->map[map_y][map_x] == 'W' || content()->map[map_y][map_x] == 'S'
			|| content()->map[map_y][map_x] == 'E' || content()->map[map_y][map_x] == ' ')
			draw_square(screen_x, screen_y, 0x000000);
	}
}

void	draw_minimap_rows(t_minimap *mini)
{
	int	map_y;
	int	map_x;
	int	grid_radius;

	grid_radius = mini->radius / MINIMAP_SCALE;
	map_y = mini->player_y - grid_radius;
	while (map_y <= mini->player_y + grid_radius)
	{
		map_x = mini->player_x - grid_radius;
		while (map_x <= mini->player_x + grid_radius)
		{
			draw_minimap_cell(map_x, map_y, mini);
			map_x++;
		}
		map_y++;
	}
}

void	draw_minimap(void)
{
	t_minimap	mini;

	mini.center_x = 100;
	mini.center_y = 100;
	mini.radius = 100;
	get_map_size(&mini.map_height, &mini.map_width);
	mini.player_x = g_game()->info.px;
	mini.player_y = g_game()->info.py;
	draw_minimap_rows(&mini);
	draw_square(mini.center_x - MINIMAP_SCALE / 2,
		mini.center_y - MINIMAP_SCALE / 2, 0xFF0000);
}

void	cast_ray(int i)
{
	g_game()->info.hit = 0;
	g_game()->info.side = -1;
	side_step();
	while(g_game()->info.hit != 1)
	{
		// printf("map = | %c |\n",map[g_game()->info.mapY][g_game()->info.mapY]);
		if (g_game()->info.sideDistx < g_game()->info.sideDisty)
		{
			g_game()->info.side = 0;
			if (content()->map[g_game()->info.mapY][g_game()->info.mapX] == '1')
			g_game()->info.hit = 1;
			else
			{
				g_game()->info.mapX += g_game()->info.step_x;
				g_game()->info.sideDistx += g_game()->info.delta_x;
			}
		}
		else
		{
			g_game()->info.side = 1;
			if (content()->map[g_game()->info.mapY][g_game()->info.mapX] == '1')
				g_game()->info.hit = 1;
			else
			{
				g_game()->info.mapY += g_game()->info.step_y;
				g_game()->info.sideDisty += g_game()->info.delta_y;
			}
			// g_game()->info.sideDisty += g_game()->info.delta_y;
			// g_game()->info.mapY += g_game()->info.step_y;
			// // ("map y => %d\n",g_game()->info.mapY);
			// g_game()->info.side = 1;
			// // ("%d\n",g_game()->info.side);
		}
		if ((g_game()->info.mapY < 0  || g_game()->info.mapX < 0) || content()->map[g_game()->info.mapY][g_game()->info.mapX] == '1')
			g_game()->info.hit = 1;		
	}
	draw_wall(i);
}

void	prepare_data()
{
	load_texture(&g_game()->textures[0], content()->no_texture);
	load_texture(&g_game()->textures[1], content()->so_texture);
	load_texture(&g_game()->textures[2], content()->ea_texture);
	load_texture(&g_game()->textures[3], content()->we_texture);
	load_gun_texture();
	g_game()->info.angle = 270;
	find_player_position(content()->map);
	// g_game()->info.px = 2.0;
	// g_game()->info.py = 2.0;
	g_game()->info.pov = 60.0;
	g_game()->info.step_x = 1;
	g_game()->info.step_y = 1;
	g_game()->keys.arrow_right = 0;
	g_game()->keys.arrow_left = 0;	
	g_game()->keys.up = 0;	
	g_game()->keys.down = 0;
	g_game()->keys.right = 0;
	g_game()->keys.left = 0;
}



void	cast_rays()
{
	int i = 0;
	while(i < WIDTH)
	{
		g_game()->info.mapX = (int)g_game()->info.px;
		g_game()->info.mapY = (int)g_game()->info.py;
		g_game()->info.ray_angle = (g_game()->info.angle - (g_game()->info.pov / 2) + (g_game()->info.pov * i / WIDTH));
		g_game()->info.angle_rad = g_game()->info.ray_angle * (M_PI / 180);
		g_game()->info.raydirx = cos(g_game()->info.angle_rad);
		g_game()->info.raydiry = sin(g_game()->info.angle_rad);
		g_game()->info.delta_x = fabs(1.0 / g_game()->info.raydirx);
		g_game()->info.delta_y = fabs(1.0 / g_game()->info.raydiry);
		// ("px => %f | py => %f | map_x => %d | map_y => %d | ray_angle => %f | angle_rad => %f | raydirx => %f | raydiry => %f \n",g_game()->info.px,g_game()->info.py,g_game()->info.mapX,g_game()->info.mapY,
		// 	g_game()->info.ray_angle,g_game()->info.angle_rad,g_game()->info.raydirx,g_game()->info.raydiry);
		cast_ray(i);
		i++;
	}
}
