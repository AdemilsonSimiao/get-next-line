#ifndef GETNEXTLINE_H
# define GETNEXTLINE_H
# include <unistd.h>
# include <stdlib.h>
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

char	*get_next_line(int fd);
char	*ft_read_stash(char *stash, int fd);
char	*ft_update_stash(char *stash, char *line);
char	*ft_building_line(char *stash);
char	*ft_rebuild_stash(char *stash, char *buffer, size_t bytes_read);
char	*ft_strchr(const char *s, int c);
size_t	ft_strlen(const char *s);
char	*ft_buffer_read(int fd, char *buffer, char *stash, ssize_t *bytes_read);
char	*ft_new_stash(char *stash, size_t return_len, size_t line_len);
void 	*ft_memcpy(void *dest, const void *src, size_t n);
#endif
