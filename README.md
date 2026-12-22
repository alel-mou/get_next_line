*This project has been created as part of the 42 curriculum by alel-mou.*

# Get Next Line

## Description

Get Next Line is a 42 Common Core project that consists of implementing a C function that reads and returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

The function is intended to work with regular text files and standard input. It returns a dynamically allocated, null-terminated string containing the next line, including its terminating newline (`\n`) when present. If the final line has no newline, it is returned as it is. The function returns `NULL` when there is nothing left to read or when an error occurs.

The main goals of the project are to understand static variables, file descriptors, the `read()` system call, buffering, and dynamic memory management without using Libft or `lseek()`.

## Instructions

### Requirements

- A C compiler (`cc`, GCC or Clang) and a POSIX-compatible environment (such as Linux).
- No external libraries or installation steps are required.

The mandatory implementation consists of `get_next_line.c`, `get_next_line_utils.c` and `get_next_line.h`. Keep these files in the root of the repository.

### Compilation and execution

Create a test file named `main.c` in the project directory:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    line = get_next_line(fd);
    while (line != NULL)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

Compile the project with the test program:

```sh
cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c -o gnl
```

The default `BUFFER_SIZE` is `42`, as defined in `get_next_line.h`. It can be overridden at compilation time to change the maximum number of bytes requested from `read()` per call:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
```

Create a sample file and execute the program:

```sh
printf 'First line\nSecond line\nLast line' > file.txt
./gnl
```

The program prints the file contents, one returned line at a time. To test standard input instead, use `STDIN_FILENO` (file descriptor `0`) in place of the opened file descriptor and omit the `open()` and `close()` calls.

Each non-`NULL` string returned by the function must be freed by the caller. The test program and sample text file are for local testing and are not part of the required submission.

## Algorithm

### Approach: buffered reading with a static remainder

The implementation uses a static pointer named `rem` inside `read_next_line()` to preserve unread characters between successive function calls. Unlike an ordinary local variable, a static local variable retains its value after the function returns. This is necessary because a single call to `read()` may read beyond the end of the line being requested.

The algorithm works as follows:

1. **Validate the input:** `get_next_line()` returns `NULL` immediately if the file descriptor is negative or `BUFFER_SIZE` is not positive.
2. **Check the remainder:** `ft_chrpos()` searches `rem` for a newline. If a complete line is already available, no additional read is needed.
3. **Read a chunk:** While no newline is found and the end of the file has not been reached, `read_into_buffer()` allocates a buffer of `BUFFER_SIZE + 1` bytes, reads up to `BUFFER_SIZE` bytes, and adds a null terminator after the actual number of bytes read.
4. **Accumulate the data:** `ft_strjoin()` appends the newly read chunk to `rem`, freeing the previous strings. Reading stops as soon as a newline is found, at end of file, or on error.
5. **Extract the line:** `ft_slice()` copies the characters up to and including the first newline. If no newline exists, it copies the remaining text, which represents the final line of the file.
6. **Preserve the remaining data:** `ft_slicef()` creates a new remainder containing the characters after the newline and frees the previous remainder. These characters will be used during the next call.
7. **Return the result:** The allocated line is returned to the caller. When both the extracted line and remainder are empty, the function frees them and returns `NULL`. Allocation and read errors also cause the function to return `NULL`, with cleanup of the relevant allocated memory.

### Example

Suppose `BUFFER_SIZE` is `8` and the file contains `Hello\nWorld\n`.

| Call | Data available after reading | Returned line | Saved remainder |
| --- | --- | --- | --- |
| 1 | `Hello\nWo` | `Hello\n` | `Wo` |
| 2 | `World\n` | `World\n` | Empty string |
| 3 | EOF | `NULL` | `NULL` |

The first read includes the beginning of the second line. Saving `Wo` prevents those characters from being lost and allows the second call to reconstruct the next line correctly.

### Justification and complexity

This approach avoids reading the entire file before returning its first line. Reading in chunks reduces the number of system calls compared with reading character by character, while the static remainder preserves data already read from the file descriptor. It also supports lines of different lengths independently of `BUFFER_SIZE`.

Using dynamically allocated strings makes the logic straightforward, but repeated concatenation and newline searches traverse increasingly long strings. For a long line of length `L` and a fixed small buffer size, this can result in quadratic time complexity, `O(L²)`, in the worst case. Slicing the remainder also requires copying its contents. Peak auxiliary memory usage for a call is linear in the amount of accumulated data plus the read buffer, rather than in the size of the entire file (unless that file consists of one long line).

## Bonus — reading from multiple file descriptors

The bonus version uses a single static variable, `static char *rem[1024];`. Each file descriptor acts as an array index. After returning a line, the function saves any characters it read past the newline in `rem[fd]`. The array persists between calls, so each descriptor keeps its own remainder. This implementation accepts descriptor numbers from `0` through `1023`.

For example, suppose a read on descriptor `3` gets `Hello\nWo`. The function returns `Hello\n` and saves `Wo` in `rem[3]`. A call on descriptor `4` uses `rem[4]`. When the caller asks for the next line on descriptor `3`, the function starts with the saved `Wo` and reads `rld\n` to complete `World\n`.

## Resources

### References

- `man 2 read` — POSIX file reading, return values, end-of-file behavior and errors.
- `man 2 open` — opening files and obtaining file descriptors.
- `man 2 close` — closing file descriptors.
- `man 3 malloc` — dynamic memory allocation and freeing memory.
- `AI`
- `The linux programming interface` — to understand file descriptors , read(), write(), open() syscalls.

### AI usage

AI was used as a learning and debugging aid to understand the behavior of `read()`, file descriptors and file offsets, static variables, buffer management, end-of-file handling, dynamic allocation and memory errors. It was also consulted about error handling for invalid or closed file descriptors and the behavior of `BUFFER_SIZE`.
