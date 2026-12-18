#include "alcu.h"

int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

void	put_str_fd(int fd, const char *s)
{
	write(fd, s, ft_strlen(s));
}

void	put_nbr(int n)
{
	char	c;

	if (n >= 10)
		put_nbr(n / 10);
	c = '0' + n % 10;
	write(1, &c, 1);
}

static char	*grow(char *old, int len, int *cap)
{
	char	*new;
	int		i;

	*cap *= 2;
	new = malloc(*cap);
	if (!new)
	{
		free(old);
		return (NULL);
	}
	i = 0;
	while (i < len)
	{
		new[i] = old[i];
		i++;
	}
	free(old);
	return (new);
}

int	read_line(int fd, char **line)
{
	char	c;
	char	*buf;
	int		len;
	int		cap;
	int		r;

	*line = NULL;
	len = 0;
	cap = 16;
	buf = malloc(cap);
	if (!buf)
		return (-1);
	r = read(fd, &c, 1);
	while (r == 1 && c != '\n')
	{
		if (len + 1 >= cap)
		{
			buf = grow(buf, len, &cap);
			if (!buf)
				return (-1);
		}
		buf[len++] = c;
		r = read(fd, &c, 1);
	}
	if (r < 0 || (r == 0 && len == 0))
	{
		free(buf);
		if (r < 0)
			return (-1);
		return (0);
	}
	buf[len] = '\0';
	*line = buf;
	return (1);
}
