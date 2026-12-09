# C printf Format Specifiers

## Syntax

```
%[flags][width][.precision][length]specifier
```

Only `%` and the specifier are required.

## Specifiers

| Specifier | Type expected | Output |
|-----------|---------------|--------|
| `%d`, `%i` | `int` | signed decimal |
| `%u` | `unsigned int` | unsigned decimal |
| `%o` | `unsigned int` | octal |
| `%x` | `unsigned int` | hex, lowercase |
| `%X` | `unsigned int` | hex, uppercase |
| `%f`, `%F` | `double` | decimal floating point (default 6 decimals) |
| `%e`, `%E` | `double` | scientific notation (`1.5e+03`) |
| `%g`, `%G` | `double` | shorter of `%f` or `%e`, trailing zeros removed |
| `%a`, `%A` | `double` | hex floating point |
| `%c` | `int` | single character |
| `%s` | `char *` | NUL-terminated string |
| `%p` | `void *` | pointer address |
| `%n` | `int *` | stores count of chars written so far (avoid) |
| `%%` | none | literal `%` |

## Length Modifiers

| Modifier | With `d i` | With `u o x X` | With `f e g a` |
|----------|-----------|----------------|----------------|
| *(none)* | `int` | `unsigned int` | `double` |
| `hh` | `signed char` | `unsigned char` | n/a |
| `h` | `short` | `unsigned short` | n/a |
| `l` | `long` | `unsigned long` | no effect |
| `ll` | `long long` | `unsigned long long` | n/a |
| `j` | `intmax_t` | `uintmax_t` | n/a |
| `z` | `ssize_t` | `size_t` | n/a |
| `t` | `ptrdiff_t` | unsigned equivalent | n/a |
| `L` | n/a | n/a | `long double` |

`float` arguments are promoted to `double` when passed to `printf`, so `%f` works for both.

## Flags

| Flag | Effect |
|------|--------|
| `-` | left-justify within the width |
| `+` | always show sign (`+5`, `-5`) |
| ` ` (space) | leading space for positive numbers |
| `0` | pad with zeros instead of spaces |
| `#` | alternate form: `0` prefix for `%o`, `0x` for `%x`, forces decimal point for floats |

`-` overrides `0`. `+` overrides space.

## Width

| Form | Meaning |
|------|---------|
| `%5d` | minimum 5 characters, right-aligned |
| `%-5d` | minimum 5 characters, left-aligned |
| `%05d` | minimum 5 characters, zero-padded |
| `%*d` | width taken from the next `int` argument |

Width is a minimum. It never truncates.

## Precision

| Form | Meaning |
|------|---------|
| `%.2f` | 2 digits after the decimal point |
| `%.3d` | at least 3 digits (zero-padded) |
| `%.5s` | at most 5 characters of the string |
| `%.*f` | precision taken from the next `int` argument |
| `%10.3f` | width 10, 3 decimals |

For `%g`, precision is the number of significant digits.

## Examples

```c
#include <stdio.h>

int main(void) {
    int n = 42;
    double pi = 3.14159265;
    const char *s = "hello";

    printf("%d\n", n);            // 42
    printf("%5d|\n", n);          //    42|
    printf("%-5d|\n", n);         // 42   |
    printf("%05d\n", n);          // 00042
    printf("%+d\n", n);           // +42
    printf("%x %X %o\n", 255, 255, 8);  // ff FF 10
    printf("%#x %#o\n", 255, 8);  // 0xff 010

    printf("%f\n", pi);           // 3.141593
    printf("%.2f\n", pi);         // 3.14
    printf("%8.3f\n", pi);        //    3.142
    printf("%e\n", pi);           // 3.141593e+00
    printf("%g\n", 0.0001);       // 0.0001
    printf("%g\n", 1000000.0);    // 1e+06

    printf("%c\n", 'A');          // A
    printf("%s\n", s);            // hello
    printf("%10s|\n", s);         //      hello|
    printf("%-10s|\n", s);        // hello     |
    printf("%.3s\n", s);          // hel

    printf("%p\n", (void *)&n);   // address
    printf("%zu\n", sizeof n);    // 4
    printf("%ld %lld\n", 1L, 1LL);
    printf("%d%%\n", 50);         // 50%
    printf("%*d\n", 6, n);        //     42
    return 0;
}
```

## Fixed-Width Integer Types

Use the macros from `<inttypes.h>`. They expand to the correct length modifier for the platform.

| Type | Signed | Unsigned | Hex |
|------|--------|----------|-----|
| `int8_t` / `uint8_t` | `PRId8` | `PRIu8` | `PRIx8` |
| `int16_t` / `uint16_t` | `PRId16` | `PRIu16` | `PRIx16` |
| `int32_t` / `uint32_t` | `PRId32` | `PRIu32` | `PRIx32` |
| `int64_t` / `uint64_t` | `PRId64` | `PRIu64` | `PRIx64` |

```c
#include <inttypes.h>

uint64_t v = 123456789012345ULL;
printf("%" PRIu64 "\n", v);
printf("%" PRIx64 "\n", v);
```

## Common Mistakes

- **Specifier/type mismatch is undefined behavior.** `%d` with a `long`, or `%s` with an `int`, can print garbage or crash.
- **`size_t` needs `%zu`**, not `%d` or `%lu`.
- **Never pass user input as the format string.** `printf(input)` allows format-string attacks. Use `printf("%s", input)`.
- **`%s` requires a NUL-terminated string.** Missing terminator reads past the buffer.
- **`%p` expects `void *`.** Cast other pointer types: `(void *)ptr`.
- **`%n` writes to memory.** Avoid it.
- **`%c` with a `char`** works because `char` is promoted to `int`. To print a `char` as a number, use `%d` or `%hhd`.
- **Use `snprintf`, not `sprintf`**, to avoid buffer overflows.

## scanf Differences

| Type | printf | scanf |
|------|--------|-------|
| `float` | `%f` | `%f` |
| `double` | `%f` (or `%lf`) | `%lf` |
| `long double` | `%Lf` | `%Lf` |
| `long` | `%ld` | `%ld` |
| `size_t` | `%zu` | `%zu` |

In `scanf`, `%lf` is required for `double`. `%f` reads into a `float`.

