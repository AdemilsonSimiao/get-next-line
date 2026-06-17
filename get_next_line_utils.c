#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	int	i;

	if (!s)
		return (NULL);
	i = 0;
	while ((s && s[i]))
	{
		if (s[i] == c)
			return ((char *)&s[i]);
		i++;
	}
	return (NULL);
}

char	*ft_buffer_read(int fd, char *buffer, char *stash, ssize_t *bytes_read)
{
	*bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (*bytes_read < 0)
	{
		free(stash);
		return (NULL);
	}
	buffer[*bytes_read] = '\0';
	stash = ft_rebuild_stash(stash, buffer, *bytes_read);
	if (stash == NULL)
	{
		free(buffer);
		return (NULL);
	}
	return (stash);
}

char	*ft_new_stash(char *stash, size_t return_len, size_t line_len)
{
	char	*new_stash;
	size_t	i_final;

	new_stash = malloc(return_len + 1);
	if (new_stash == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	i_final = 0;
	while (i_final < return_len)
	{
		new_stash[i_final] = stash[line_len + i_final];
		i_final++;
	}
	new_stash[return_len] = '\0';
	free(stash);
	return (new_stash);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	char		*d;
	const char	*s;
	size_t		i;

	if (!src)
		return (NULL);
	d = (char *)dest;
	s = (const char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	d[i] = '\0';
	return (dest);
}
