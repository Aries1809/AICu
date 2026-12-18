#include "alcu.h"

static int	parse_heap(const char *s, int *out)
{
	int	i;
	int	n;

	if (!s[0])
		return (0);
	i = 0;
	n = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9' || i >= 5)
			return (0);
		n = n * 10 + (s[i] - '0');
		i++;
	}
	if (n < 1 || n > MAX_ITEMS)
		return (0);
	*out = n;
	return (1);
}

static int	push_heap(t_board *board, int value)
{
	int	*new;
	int	i;

	if (board->count == board->cap)
	{
		new = malloc(sizeof(int) * board->cap * 2);
		if (!new)
			return (0);
		i = 0;
		while (i < board->count)
		{
			new[i] = board->heaps[i];
			i++;
		}
		free(board->heaps);
		board->heaps = new;
		board->cap *= 2;
	}
	board->heaps[board->count++] = value;
	return (1);
}

int	load_board(int fd, t_board *board)
{
	char	*line;
	int		value;
	int		r;

	board->count = 0;
	board->cap = 16;
	board->heaps = malloc(sizeof(int) * board->cap);
	if (!board->heaps)
		return (0);
	r = read_line(fd, &line);
	while (r == 1)
	{
		if (line[0] == '\0')
		{
			free(line);
			break ;
		}
		if (!parse_heap(line, &value) || !push_heap(board, value))
		{
			free(line);
			return (0);
		}
		free(line);
		r = read_line(fd, &line);
	}
	if (r < 0 || board->count == 0)
		return (0);
	return (1);
}
