*This project has been created as part of the 42 curriculum by adedias-.*

# Description

This project implements the `get_next_line` function in C. Its goal is to read from a file descriptor and return one line at a time, including the terminating newline if present. The implementation is designed to handle partial reads, preserve data between calls, and work with any line length using a fixed `BUFFER_SIZE`.

# Instructions

1. Open a terminal in the project root: `/mnt/c/Users/42pc/Desktop/cadete_projects/gnl`
2. Compile using `gcc`:

```sh
gcc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

3. Run the compiled program:

```sh
./gnl
```

4. The example `main.c` opens `text.txt` and prints the first line returned by `get_next_line`.

> If you use the `teste/` version, compile `teste/get_next_line.c` and `teste/get_next_line_utils.c` instead.

# Resources

- `read(2)` system call documentation
- `malloc(3)` and `free(3)` memory allocation references
- 42 subject description for `get_next_line`
- C string handling articles and tutorials

AI usage:
- AI assisted in writing and organizing this README
- AI helped describe the implementation flow and algorithm justification
- The actual code logic and project implementation were developed by the project author

# Implementation Flow

The project follows these ordered flows:

1. `get_next_line` is called with a file descriptor.
2. The function validates the descriptor and `BUFFER_SIZE`.
3. `ft_read_stash` ensures the static stash contains at least one complete line or EOF.
4. `ft_verify_stash` checks whether the stash already includes a newline.
5. If no newline is found, `ft_append_stash` reads another block from the descriptor.
6. `ft_append_stash` uses a temporary buffer, reads up to `BUFFER_SIZE` bytes, and appends them to the stash with `ft_strjoin`.
7. Once a full line exists in the stash, `ft_fetch_line` extracts the next line.
8. `ft_fetch_line` creates the returned line and updates the stash to keep any remaining characters.
9. Supporting utilities (`ft_strlen`, `ft_strchr`, `ft_substr`, `ft_memcpy`) handle string length, searching, substring creation, and byte copying.

# Algorithm Explanation and Justification

The selected algorithm is a stash-based, incremental read algorithm.

- `get_next_line` must return one full line at a time without losing unread bytes.
- A static `stash` keeps leftover data between calls, which is essential for reading one line at a time from a stream.
- Reading is done in fixed-size blocks (`BUFFER_SIZE`) to avoid reading one byte at a time and to support efficient I/O.
- `ft_verify_stash` avoids unnecessary reads if a complete line is already present.
- `ft_append_stash` appends new data in a safe, allocated string and preserves previously read content.
- `ft_fetch_line` splits the stash into the returned line and the remaining tail, so the next call continues correctly.

Justification:
- This algorithm works for files with arbitrarily long lines by reading in chunks and storing unfinished lines.
- It is memory-efficient because it only allocates what is needed for the current stash and returned line.
- It maintains correctness across repeated calls, which is the core requirement of `get_next_line`.
- It separates concerns into utility functions, making the implementation easier to understand, test, and debug.
