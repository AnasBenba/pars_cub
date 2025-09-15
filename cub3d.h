/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenba <abenba@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 10:22:06 by abenba            #+#    #+#             */
/*   Updated: 2025/09/15 15:20:04 by abenba           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "libft/libft.h"
# include <X11/keysym.h>
# include <math.h>
# include <stdbool.h>
# include <stdlib.h>

typedef char	t_char;

typedef struct t_GC
{
	void		*ptr;
	struct t_GC	*next;
}				t_garcol;

typedef struct file_content
{
	char		*no_texture;
	char		*so_texture;
	char		*we_texture;
	char		*ea_texture;
	int			floor_color;
	int			ceiling_color;
	char		**map;
	int			map_width;
	int			map_height;
	int			red;
	int			green;
	int			blue;
	t_garcol	*g_head;
	int			x;
	int			y;
}				t_content;

typedef struct s_parse
{
	int			no;
	int			so;
	int			we;
	int			ea;
	int			c;
	int			f;
	int			map_flag;
	int			flag_c_f;
	int			flag;
	int			tex_num;
	int			colors_num;
	int			map_end;
	int			len_up;
	int			len_down;
}				t_parse;

typedef struct point
{
	int			x;
	int			y;
}				t_point;

typedef struct queue
{
	t_point		*data;
	int			front;
	int			back;
	int			capacity;
}				t_queue;

void			error(char *msg);
int				check_file(char *file);
int				valid_name(char *file, char *extention);
t_content		*content(void);
t_parse			*parse(void);
void			*gc_malloc(size_t size);
void			gc_collect(void);
int				check_texturs(char *line);
int				empty_line(char *line);
int				add_key(char *line);
int				valid_content(int fd);
int				check_colors(char *line);
void			floor_color(char **str);
int				valid_map(char *file);
int				valid_h_w_walls(void);
void			print_content(void);
int				player_number(void);
int				texturs_or_colors(int key, char *tmp);
int				map_lines(char *line);
int				add_colors(void);
int				count_commas(char *color, int *i);
void			all_colors(char *identifier);
int				process_line(char *line);
int				change_space(int x, int y, int height, int width);
int				closed(void);
int				valid_map_line(char *line);
void			add_in_queue(t_queue *q, t_point point);
int				init_queue(t_queue *q, int capacity);
t_point			out_of_queue(t_queue *q);
int				up(int i, int y);
int				init_map(void);

#endif