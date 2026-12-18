#ifndef ALCU_H
# define ALCU_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

# define MAX_ITEMS 10000
# define MAX_TAKE 3

typedef struct s_board
{
	int	*heaps;
	int	count;
	int	cap;
}	t_board;

/* io.c */
int		ft_strlen(const char *s);
void	put_str_fd(int fd, const char *s);
void	put_nbr(int n);
int		read_line(int fd, char **line);

/* parse.c */
int		load_board(int fd, t_board *board);

/* display.c */
void	print_board(t_board *board);

/* ai.c */
int		ai_move(t_board *board);

#endif
