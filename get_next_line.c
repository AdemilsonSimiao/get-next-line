#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_read_stash(stash, fd);
	if (!stash)
		return (NULL);
	line = ft_building_line(stash);
	if (!line)
		return (NULL);
	stash = ft_update_stash(stash, line);
	return (line);
}

char	*ft_read_stash(char *stash, int fd)
{
	ssize_t	bytes_read;
	char	*buffer;

	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		if (ft_strchr(stash, '\n'))
			break ;
		stash = ft_buffer_read(fd, buffer, stash, &bytes_read);
	}
	free(buffer);
	if (stash == NULL || stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	return (stash);
}

char	*ft_building_line(char *stash)
{
	size_t	line_len;
	size_t	i_line;
	char	*line;

	line_len = 0;
	while (stash[line_len] && stash[line_len] != '\n')
		line_len++;
	if (stash[line_len] == '\n')
		line_len++;
	line = malloc(line_len + 1);
	if (line == NULL)
		return (NULL);
	line[line_len] = '\0';
	i_line = 0;
	while (i_line < line_len)
	{
		line[i_line] = stash[i_line];
		i_line++;
	}
	return (line);
}

char	*ft_update_stash(char *stash, char *line)
{
	size_t	return_len;
	size_t	line_len;

	line_len = ft_strlen(line);
	return_len = 0;
	while (stash[line_len + return_len])
		return_len++;
	if (return_len == 0)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = ft_new_stash(stash, return_len, line_len);
	return (stash);
}

char	*ft_rebuild_stash(char *stash, char *buffer, size_t bytes_read)
{
	size_t	stash_len;
	char	*new_stash;

	stash_len = ft_strlen(stash);
	new_stash = malloc(stash_len + (size_t)bytes_read + 1);
	if (new_stash == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	if (stash_len > 0)
		ft_memcpy(new_stash, stash, stash_len);
	if ((size_t)bytes_read > 0)
		ft_memcpy(new_stash + stash_len, buffer, (size_t)bytes_read);
	new_stash[stash_len + (size_t)bytes_read] = '\0';
	free(stash);
	return (new_stash);
}
