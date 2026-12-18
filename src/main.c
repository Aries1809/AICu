#include "alcu.h"

static int	parse_choice(const char *s, int max, int *out)
{
	int	i;
	int	n;

	if (!s[0])
		return (0);
	i = 0;
	n = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9' || i >= 2)
			return (0);
		n = n * 10 + (s[i] - '0');
		i++;
	}
	if (n < 1 || n > max)
		return (0);
	*out = n;
	return (1);
}

static int	player_move(t_board *board, int *take)
{
	char	*line;
	int		max;
	int		ok;

	max = board->heaps[board->count - 1];
	if (max > MAX_TAKE)
		max = MAX_TAKE;
	while (1)
	{
		put_str_fd(1, "Please choose between 1 and ");
		put_nbr(max);
		put_str_fd(1, " items\n");
		if (read_line(0, &line) != 1)
			return (0);
		ok = parse_choice(line, max, take);
		if (!ok)
		{
			put_str_fd(1, line);
			put_str_fd(1, " - Invalid choice\n");
		}
		free(line);
		if (ok)
			return (1);
	}
}

static int	play(t_board *board, int *ai_lost)
{
	int	ai_turn;
	int	take;

	ai_turn = 1;
	print_board(board);
	while (board->count > 0)
	{
		if (ai_turn)
		{
			take = ai_move(board);
			put_str_fd(1, "AI took ");
			put_nbr(take);
			put_str_fd(1, "\n");
		}
		else if (!player_move(board, &take))
			return (0);
		board->heaps[board->count - 1] -= take;
		if (board->heaps[board->count - 1] == 0)
			board->count--;
		print_board(board);
		*ai_lost = ai_turn;
		ai_turn = !ai_turn;
	}
	return (1);
}

static int	open_input(int argc, char **argv)
{
	if (argc == 1)
		return (0);
	if (argc > 2)
		return (-1);
	return (open(argv[1], O_RDONLY));
}

int	main(int argc, char **argv)
{
	t_board	board;
	int		fd;
	int		ok;
	int		ai_lost;

	board.heaps = NULL;
	fd = open_input(argc, argv);
	ok = (fd >= 0 && load_board(fd, &board));
	if (fd > 0)
		close(fd);
	if (!ok)
	{
		free(board.heaps);
		put_str_fd(2, "ERROR\n");
		return (1);
	}
	ai_lost = 0;
	if (play(&board, &ai_lost))
	{
		if (ai_lost)
			put_str_fd(1, "You are the winner! Congratulations!\n");
		else
			put_str_fd(1, "The AI wins! Better luck next time.\n");
	}
	free(board.heaps);
	return (0);
}
