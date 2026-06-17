#include "get_next_line.h"
char *get_next_line(int fd)
{
	static char *stash;
	char *line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
//Leitura utilizando o fd como base e armazenando no stash
	stash = ft_read_stash(stash, fd);
	if (!stash)
		return (NULL);
//Criação 
	line = ft_building_line(stash);
	if (!line)
		return (NULL);
//Atualização do stash
	stash = ft_update_stash(stash, line);
	return (line);
}

char *ft_read_stash(char *stash, int fd)
{
	ssize_t bytes_read;
	char *buffer;

	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		if (ft_strchr(stash, '\n'))
			break;
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(buffer);
			free(stash);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		stash = ft_rebuild_stash(stash, buffer, bytes_read);
		if (stash == NULL)
		{
			free(buffer);
			return (NULL);
		}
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

char *ft_building_line(char *stash)
{
	size_t line_len;
	size_t i_line;
	char *line;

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

char *ft_update_stash(char *stash, char *line)
{
	char *new_stash;
	size_t i_final;
	size_t return_len;
	size_t line_len;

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
	stash = new_stash;
	return (stash);
}

char *ft_rebuild_stash(char *stash, char *buffer, size_t bytes_read)
{
	size_t j_cpy;
	size_t j_join;
	size_t stash_len;
	char *new_stash;

	stash_len = ft_strlen(stash);
	new_stash = malloc(stash_len + (size_t)bytes_read + 1);
	if (new_stash == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	j_cpy = 0;
	while (j_cpy < stash_len)
	{
		new_stash[j_cpy] = stash[j_cpy];
		j_cpy++;
	}
	j_join = 0;
	while (j_join < (size_t)bytes_read)
	{
		new_stash[stash_len + j_join] = buffer[j_join];
		j_join++;
	}
	new_stash[stash_len + (size_t)bytes_read] = '\0';
	free(stash);
	return (new_stash);
}
