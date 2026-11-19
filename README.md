*This project has been created as part of the 42 curriculum by pakiki.*

# 🖨️ `ft_printf`

> 🧩 A modular C recoding of `printf()` (`libftprintf.a`) built on top of `libft` using `<stdarg.h>` — without internal `libc` output buffering.

---

## 📖 Description

`ft_printf` implements `int ft_printf(const char *format, ...)` and archives it into `libftprintf.a` at the repository root. It focuses on variadic argument handling, accurate byte-count return values, safe integer/pointer conversions, and clean modular structure using `libft` (`ft_putchar_fd`, `ft_putstr_fd`, `ft_putnbr_fd`, and `ft_strlen`).

### 🎯 Supported Conversions

| Specifier | Behavior | 🛡️ Edge / Null Handling |
| :---: | :--- | :--- |
| `%c` | 🔤 Prints a single character | Extracted via `int` promotion, cast to `char` |
| `%s` | 📝 Prints a null-terminated string | Prints `"(null)"` when pointer is `NULL` |
| `%p` | 📍 Prints a `void *` pointer address in hex (`0x...`) | Prints `"(nil)"` when pointer is `NULL` |
| `%d` / `%i` | 🔢 Prints a signed base-10 integer | Safe handling for `INT_MIN` / `INT_MAX` |
| `%u` | ➕ Prints an unsigned base-10 integer | Full `unsigned int` range (`0` to `UINT_MAX`) |
| `%x` | 🔡 Prints unsigned hex in **lowercase** (`0-9a-f`) | Base 16 without forced prefix in mandatory spec |
| `%X` | 🔠 Prints unsigned hex in **uppercase** (`0-9A-F`) | Base 16 without forced prefix in mandatory spec |
| `%%` | 💯 Prints a literal percent sign (`%`) | Consumes no variadic argument |

---

## 🛠️ Instructions

### ⚙️ Compilation

Build `libftprintf.a` at the repository root using `ar` (via `make`):

```bash
make
```

| Command | Action |
| :--- | :--- |
| `make` / `make all` | 🏗️ Builds `libftprintf.a` (and `libft` objects if integrated) |
| `make clean` | 🧹 Removes compiled object files (`.o`) |
| `make fclean` | 🗑️ Removes object files and `libftprintf.a` |
| `make re` | 🔄 Runs `fclean` followed by `all` for a clean rebuild |

### 🚀 Usage

Include `ft_printf.h` and link `libftprintf.a` when compiling your program:

```c
#include "ft_printf.h"

int	main(void)
{
	int	ret;

	ret = ft_printf("Char: %c | Str: %s | Hex: %x\n", 'Z', "hello", 42);
	ft_printf("Printed %d chars\n", ret);
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o ft_printf_test
./ft_printf_test
```

---

## 🧠 Algorithm and Data Structure

### 1️⃣ Single-Pass Format Scanner & Specifier Dispatcher

```text
format string ──▶ linear scan (*format)
                    │
                    ├─ not '%' ─────────▶ write char ────────▶ total += 1
                    │
                    └─ '%' + spec ─────▶ ft_convert(spec, &args)
                                           ├─ extract typed va_arg
                                           ├─ emit via libft helpers
                                           └─ return byte count ─▶ total += count
```

`ft_printf` scans `format` in a single left-to-right pass using a `va_list` (`va_start`, `va_arg`, `va_end`) and accumulates emitted bytes in `total`:

* 🔤 **Literal characters:** Any character other than `%` is written directly and increments `total` by `1`.
* 🔀 **Conversion specifiers:** When `%` is followed by a conversion character (`c`, `s`, `p`, `d`, `i`, `u`, `x`, `X`, or `%`), `ft_convert` pulls the matching variadic argument, delegates output to `libft` helpers (`ft_putchar_fd`, `ft_putstr_fd`, `ft_putnbr_fd`, `ft_strlen`), and adds the returned byte count to `total`.

💡 **Justification:** The project specifies skipping `libc`-style internal buffer management, and mandatory conversions read arguments sequentially without positional indices or bonus width/precision flags. A linear pass avoids extra parsing structures or dynamic allocations while keeping byte counting exact.

### 2️⃣ Recursive Base Conversion & Safe Width Types

Numeric and pointer conversions print digits recursively by dividing by the target base (`10` or `16`) to emit higher-order digits first and indexing the base alphabet with `value % base_len` as the call stack unwinds:

* ➖ **Signed integers (`%d`, `%i`):** Widened to `long` when negating/counting digits so `INT_MIN` (`-2147483648`) cannot overflow a signed 32-bit value.
* 🔢 **Unsigned & hex values (`%u`, `%x`, `%X`):** Read as `unsigned int` and passed in wide unsigned types so values above `INT_MAX` are preserved.
* 🧭 **Pointers (`%p`):** Cast through `uintptr_t` to an unsigned integer type before base-16 formatting so pointer addresses are never truncated on 64-bit systems.

💡 **Justification:** Recursion naturally orders digits from most-significant to least-significant without heap allocation or a reverse buffer, while `uintptr_t` and widened unsigned/signed types prevent truncation and overflow.

---

## 📚 Resources

* 📄 **Manual pages:** `man 3 printf`, `man 3 stdarg`, `man 1 ar`
* 🌐 **C references:** [cppreference — Variadic arguments](https://en.cppreference.com/w/c/variadic), [cppreference — `uintptr_t` (`<stdint.h>`)](https://en.cppreference.com/w/c/types/integer)
* 🎓 **42 Curriculum:** `ft_printf` subject, `libft`, and Piscine base conversion exercises (`ft_putnbr_base`).

### 🤖 AI Usage

AI was used as a development and documentation assistant for:

* 🐛 **C syntax & type debugging:** Explaining `INT_MIN` / `uintptr_t` safety, debugging some errors.
* 🏗️ **Architecture & documentation:** Exploring integer/base helper patterns (including Piscine-style base conversion) and formatting this `README.md`.

✅ All code was reviewed and verified against `libft.h` and standard `printf` behavior.