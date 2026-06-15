#include "get_next_line.h"
size_t ft_strlen(char *str)
{
	while (*str)
		str++;
	return (str);
}

char *ft_strchr(const char *s, int c)
{
	int i;
	i = 0;
	while ((s && s[i]))
	{
		if (s[i] == c)
			return ((char *)&s[i]);
		i++;	
	}	
	return (NULL);
}
