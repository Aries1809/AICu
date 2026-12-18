#include "alcu.h"

int	ai_move(t_board *board)
{
	int	want_last;
	int	current;
	int	i;
	int	take;

	current = board->count - 1;
	want_last = 0;
	i = 0;
	while (i < current)
	{
		if ((want_last == 0 && board->heaps[i] % 4 == 1)
			|| (want_last == 1 && board->heaps[i] % 4 == 0))
			want_last = 1;
		else
			want_last = 0;
		i++;
	}
	if (want_last)
		take = board->heaps[current] % 4;
	else
		take = (board->heaps[current] - 1) % 4;
	if (take == 0)
		take = 1;
	return (take);
}
