#include "alcu.h"

#define CHUNK 512

static void	print_heap(int n)
{
	static char	buf[CHUNK];
	int			i;
	int			total;
	int			len;

	if (!buf[0])
	{
		i = 0;
		while (i < CHUNK)
		{
			if (i % 2 == 0)
				buf[i] = '|';
			else
				buf[i] = ' ';
			i++;
		}
	}
	total = n * 2 - 1;
	while (total > 0)
	{
		len = total;
		if (len > CHUNK)
			len = CHUNK;
		write(1, buf, len);
		total -= len;
	}
	write(1, "\n", 1);
}

void	print_board(t_board *board)
{
	int	i;

	i = 0;
	while (i < board->count)
	{
		print_heap(board->heaps[i]);
		i++;
	}
}
