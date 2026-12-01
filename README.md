# Linux system programming exercises

[![CI](https://github.com/Ruturaj54/Linux-System-Programming/actions/workflows/ci.yml/badge.svg)](https://github.com/Ruturaj54/Linux-System-Programming/actions/workflows/ci.yml)

Small C programs that use the POSIX file API directly: `open`, `read`, `write`, `close`, `access`, `stat` and `lstat`, with errors reported through `errno`, `strerror` and `perror`. Each file starts with the exercise it solves and ends with a recorded run.

## Build

```bash
make          # every exercise into bin/
./bin/Assignment1_4
```

CI builds every program with `-Wall -Wextra -Werror` and runs a few of them against the sample files.

## Exercises

| File | Exercise | System calls |
| --- | --- | --- |
| [Assignment1_1.c](Assignment1_1.c) | Open a file and print its descriptor; report errors with `strerror(errno)` | `open`, `close` |
| [Assignment1_1-2.c](Assignment1_1-2.c) | The same, reporting errors with `perror` | `open`, `close` |
| [Assignment1_2.c](Assignment1_2.c) | Open in a mode the user picks (R, W, RW, A), comparing characters | `open` with `O_RDONLY`, `O_WRONLY`, `O_RDWR`, `O_APPEND` and `O_CREAT` |
| [Assignment1_2-2.c](Assignment1_2-2.c) | The same, comparing with `strcmp` | as above |
| [Assignment1_3.c](Assignment1_3.c) | Check read, write or execute permission for the current process | `access` |
| [Assignment1_4.c](Assignment1_4.c) | Print a file's metadata: inode, owner, permission bits, links, size, times and type | `lstat`, `S_IS*` macros |
| [Assignment1_5.c](Assignment1_5.c) | Read N bytes, or fewer if the file is shorter | `read` |
| [Assignment2_1.c](Assignment2_1.c) | Print a whole file through a 1 KB buffer loop and count the bytes | `read`, `write` |

Sample inputs: `Demo.txt`, `Marvellous.txt`, and `NoAccess1.txt` for the permission check (remove its write permission with `chmod a-w NoAccess1.txt` to see access denied).

## Fixes in December 2026

- Every `scanf("%s")` is bounded to its buffer size and checks its return value.
- Append mode opens with `O_WRONLY | O_APPEND | O_CREAT`; without an access mode the descriptor was read-only, so appends failed.
- The lowercase helper used `sizeof` on a pointer as the string length and skipped `'A'` and `'Z'`; it now walks to the terminator with `tolower`.
- `Assignment1_5` printed a buffer that `read` never terminated; it now allocates one extra byte and terminates it.
- `Assignment1_4` printed the raw `st_mode` as the "file type"; it now prints the permission bits and decodes the type with the `S_IS*` macros.
- `Assignment2_1` read one byte per system call and never printed the total; it now reads 1 KB at a time, flushes `stdout` before raw `write` calls so output stays in order, and reports the byte count.

Written while learning Linux system programming in a course.
