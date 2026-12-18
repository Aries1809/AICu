#include <unistd.h>
 
void	put_str(char *s)
{
	int	i = 0;
	while (s[i])
		i++;
	write(1, s, i);
}
 
void	put_int(int i)
{
	char	c;
	if (i >= 10)
		put_int(i / 10);
	c = '0' + i % 10;
	write(1, &c, 1);
}
 
int	read_int(int *out)
{
	char	c;
	int		r;
	int		i = 0;
	int		len = 0;
	int		bad = 0;
 
	r = read(0, &c, 1);
	if (r <= 0)
		return (-1);
	while (r == 1 && c != '\n')
	{
		if (c >= '0' && c <= '9' && len < 9)
			i = i * 10 + (c - '0');
		else
			bad = 1;
		len++;
		r = read(0, &c, 1);
	}
	if (bad || len == 0)
		return (0);
	*out = i;
	return (1);
}
 
void	print_heaps(int *heap, int current)
{
	int	i = 0;
	while (i <= current)
	{
		put_int(heap[i]);
		put_str(" ");
		i++;
	}
	put_str("\n");
}
 
int	ai_move(int *heap, int current)
{
	int	strategy = 0;
	int	i = 0;
	int	take;
 
	while (i < current)
	{
		if ((strategy == 0 && heap[i] % 4 == 1) || (strategy == 1 && heap[i] % 4 == 0))
			strategy = 1;
		else
			strategy = 0;
		i++;
	}
	if (strategy == 1)
		take = heap[current] % 4;
	else
		take = (heap[current] - 1) % 4;
	if (take == 0)
		take = 1;
	return (take);
}
 
int	main(void)
{
	int	heap[6] = {1, 2, 3, 4, 5};
	int	current = 4;
	int	turn = 0;
	int	take;
	int	r;
 
	while (current >= 0)
	{
		print_heaps(heap, current);
		if (turn == 0)
		{
			take = ai_move(heap, current);
			put_str("AI takes ");
			put_int(take);
			put_str("\n");
		}
		else
		{
			put_str("Player turn: ");
			r = read_int(&take);
			if (r == -1)
				return (0);
			if (r == 0 || take < 1 || take > 3 || take > heap[current])
			{
				put_str("Invalid move\n");
				continue ;
			}
		}
		heap[current] -= take;
		if (heap[current] == 0)
			current--;
		turn = !turn;
	}
	if (turn == 0)
		put_str("AI wins!\n");
	else
		put_str("Player wins!\n");
	return (0);
}
