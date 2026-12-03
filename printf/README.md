*This project has been created as part of the 42 curriculum by ltalpain.*

# ft_printf

## Description

**ft_printf** is a re-implementation of the C library function `printf()`. The goal of the project is to learn how **variadic functions** work in C (`<stdarg.h>`), and to build a small, reusable static library (`libftprintf.a`) that can later be added to other projects.

The prototype is the same as the original:

```c
int ft_printf(const char *format, ...);
```

The function writes the formatted text on the standard output and returns the number of characters written, like the original `printf()`. As required by the subject, it does **not** reproduce the buffer management of the original: it only uses `write`, and the `va_start`, `va_arg`, `va_end` macros (no `malloc`, no `stdio`).

The following conversions are handled:

| Conversion | Prints |
|---|---|
| `%c` | a single character |
| `%s` | a string |
| `%p` | a `void *` pointer in hexadecimal, prefixed with `0x` |
| `%d` | a signed decimal number |
| `%i` | a signed integer in base 10 |
| `%u` | an unsigned decimal number |
| `%x` | an unsigned number in lowercase hexadecimal |
| `%X` | an unsigned number in uppercase hexadecimal |
| `%%` | a percent sign (no argument is consumed) |

Only the mandatory part is implemented (no flags, width or precision).

## Instructions

### Requirements

- `cc` (gcc or clang) and `make`
- The library is compiled with `-Wall -Wextra -Werror`.

### Building

```sh
make          # builds libftprintf.a
make clean    # removes the object (.o) and dependency (.d) files
make fclean   # removes the objects and libftprintf.a
make re       # fclean, then rebuilds everything
```

Running `make` twice in a row does not relink anything. Object files are rebuilt when their source file, the `Makefile`, or any header they include changes. The archive is created with `ar rcs`.

### Using the library

Include `ft_printf.h` in your code and link against `libftprintf.a`:

```sh
# from the directory that contains ft_printf.h and libftprintf.a
cc -Wall -Wextra -Werror main.c -L. -lftprintf -I .
```

Example:

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("Hello %s! %d in hex is 0x%x, 100%%\n", "42", 255, 255);
	ft_printf("(%d characters written)\n", n);
	return (0);
}
```

Output:

```
Hello 42! 255 in hex is 0xff, 100%
(35 characters written)
```

### Testing

The library was tested with a custom test program, `testprintf.c` (not part of the library and not compiled by the `Makefile`, generated with AI assistance). Each test calls both the real `printf` and `ft_printf` in a separate process and compares:

- the exact bytes written on the standard output (including `'\0'` characters),
- the returned value.

Running every call in its own process means that a crash or an infinite loop in `ft_printf` is reported as a failed test without stopping the others. The tests cover each conversion with normal and edge values (`0`, `INT_MIN`, `INT_MAX`, `UINT_MAX`, negative numbers given to `%u`, `%x` and `%X`, `NULL` for `%s` and `%p`, `%%` in every position, long strings), several conversions in a single call, and text before, between and after the conversions.

```sh
make
cc -w testprintf.c -L. -lftprintf -o testprintf
./testprintf        # every test, OK or KO, then a summary
./testprintf -q     # only the failures and the summary
```

The expected values for `NULL` (`(null)` and `(nil)`) are those of the GNU C library on Linux.

## Behavior

- **Return value**: the number of characters written, `'\0'` characters printed by `%c` included.
- **`%s` with `NULL`**: prints `(null)`, like glibc.
- **`%p` with `NULL`**: prints `(nil)`, like glibc. Any other pointer is printed as `0x` followed by its value in lowercase hexadecimal.
- **`%u`, `%x`, `%X`**: the argument is read as an `unsigned int`, so a negative number is printed as its unsigned value (`ft_printf("%x", -1)` prints `ffffffff`).
- **`%c`**: the argument is read with `va_arg(ap, int)`, because a `char` is promoted to `int` when passed to a variadic function.
- **Errors**: `-1` is returned, and nothing is written, if the format is `NULL` or ends with an unpaired `%`, as the original does.
- **Unknown conversions** (`%k`...) are not defined by the subject. Here, they are ignored: nothing is printed and no argument is consumed.

## Project structure

| File | Content |
|---|---|
| `ft_printf.h` | the prototypes, the includes and the hexadecimal digits string |
| `ft_printf.c` | `ft_printf`: validates the format, then runs the main loop and dispatches each conversion |
| `ft_parse.c` | reading of the format string: counting the conversions, finding the n-th one, printing the text around them |
| `ft_print_char.c` | writing a character and a string, updating the counter |
| `ft_print_nbr.c` | writing signed and unsigned decimal numbers |
| `ft_print_hex.c` | writing numbers in hexadecimal, lowercase or uppercase |
| `ft_print_ptr.c` | writing a pointer (`%p`) |
| `Makefile` | builds `libftprintf.a` |

## Algorithm and data structures

### Data structures

There is no dynamic data structure. The whole state of a call is:

- the format string, which is only read,
- a `va_list`, to get the arguments one by one,
- an `int` counter of the characters written. Its address is given to every function that writes, so that each one increments it. This avoids global variables and gives the return value at the end.

### Algorithm

1. **Validation**: if the format is `NULL`, or ends with an odd number of `%` (an unpaired `%`), `-1` is returned immediately.
2. **Counting** (`ft_argcounter`): the format is read once to count the conversions. A `%` and the character that follows it count as one unit, so `%%` is one conversion, which makes `%%d` read as a `%` followed by the plain text `d`.
3. **Main loop**: for each conversion number `i`, `ft_findtype` reads the format from the start, writes the literal text located between conversion `i - 1` and conversion `i`, and returns the character that follows the `%` of conversion `i`. `ft_printf` then reads the argument with `va_arg`, using the type that matches this character (`int` for `d`, `i` and `c`, `unsigned int` for `u`, `x` and `X`, `char *` for `s`, `void *` for `p`), and calls the corresponding writing function.
4. **End of the format**: after the last conversion, `ft_printend` writes the remaining text. If the format has no conversion at all, it is written as it is.
5. The counter is returned.

### Writing the numbers

- **Decimal** (`%d`, `%i`, `%u`): a recursive function writes the digits of `n / 10` first, then the last digit `n % 10`, which gives the digits in the right order without any buffer. `0` is handled separately, since recursion on `0` would print nothing. For `%d` the number is first stored in a `long`, so that `INT_MIN` can be negated without overflow.
- **Hexadecimal** (`%x`, `%X`, `%p`): the same recursion with `n / 16` and `n % 16`, and a lookup string `"0123456789abcdef"` to turn a digit into a character. Uppercase is obtained by converting the letters. For `%p`, the pointer is converted to an `unsigned long`, which is large enough to hold an address on a 64-bit system, and `0x` is written first.

### Why these choices

- **No allocation**: writing digits by recursion avoids an `itoa`-like function that would need `malloc` and a failure path. The project has no possible memory leak.
- **No buffer**: the subject forbids reproducing the buffer management of the original, and writing characters directly with `write` keeps the code simple and the output in order. The counter is incremented in a single place, `ft_writechar`, so the return value is always consistent with what was written.
- **A counter given by pointer** instead of a return value from each function: a writing function does not need to return anything, which keeps each function small and under the limits of the Norm.
- **One writing function per kind of data**, in separate files: adding a conversion means adding one writing function and one branch in the dispatch.

### Limits

- The format is read again from the beginning for every conversion, so the cost is proportional to the length of the format multiplied by the number of conversions. This is acceptable for the size of a typical format.
- Each character is written with its own `write` call, which is slower than a buffered output. The subject asks for no buffer management, so this is intentional.
- The bonus part (flags `-0.# +` and field width) is not implemented. It would require a different way of reading the format (a conversion would no longer be a `%` followed by one character), so a parser that reads the whole conversion specification would have to replace the current one.

## Resources

### References

- [`printf(3)`, Linux manual page](https://man7.org/linux/man-pages/man3/printf.3.html)
- [`stdarg(3)`, Linux manual page](https://man7.org/linux/man-pages/man3/stdarg.3.html)

### Use of AI

AI (Claude, by Anthropic) was used as a learning, planning and testing assistant:

- **Understanding**: explanations of how variadic functions work (`va_list`, `va_start` and its last named parameter, `va_arg`, `va_end`), of argument promotions (why `%c` is read with `va_arg(ap, int)`), of the differences between `%d` and `%i`, of `%u`, `%x`, `%X` and `%p`, of what the original `printf` prints for `NULL` and when it returns `-1`.
- **Planning**: a diagram of how to split my functions into files while respecting the Norm limits (5 functions per file, 25 lines per function), and the list of prototypes of `ft_printf.h`, which I copied from AI's answer.
- **Testing**: generation of the test program `testprintf.c` described above, and runs of `norminette` and of memory checkers on my code, whose results AI reported to me.
- **Debugging and review**: AI explained the causes of several bugs (reading past the end of the format string, a wrong condition in a loop, an invalid return value for a function returning a pointer, a missing `NULL` check) and gave hints or questions to find the fix. I wrote the corrections myself.
- **Documentation**: this README was drafted with AI assistance from the subject and from my `libft` README, then reviewed and modified.

**The code of the functions of the library was written by me.**