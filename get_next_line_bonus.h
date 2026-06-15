#ifndef GETNEXTLINEBONUS_H
# define GETNEXTLINEBONUS_H
# include <unistd.h>
# include <stdlib.h>
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

char		*get_next_line(int fd);
static char	*ft_read_stash(char *stash, int fd);
static char	*ft_update_stash(char *stash, size_t line_len);
static char	*ft_building_line(char *stash);
static char	*ft_rebuild_stash(char *stash, char *buffer, size_t bytes_read);
char		*ft_strchr(const char *s, int c);
size_t	ft_strlen(const char *s);
#endif
