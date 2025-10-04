#include <limits.h>
#include <stdbool.h>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

// You must implement this for your OS (write to VGA, serial, etc.)
extern int putchar(int c);

static bool print(const char* data, size_t length) {
    const unsigned char* bytes = (const unsigned char*) data;
    for (size_t i = 0; i < length; i++)
        if (putchar(bytes[i]) == EOF)
            return false;
    return true;
}

static bool print_number(long long value, int base, bool is_signed) {
    char buffer[32];
    char* p = buffer + sizeof(buffer);
    *--p = '\0';

    unsigned long long uval;

    if (is_signed && value < 0) {
        uval = (unsigned long long)(-value);
    } else {
        uval = (unsigned long long)value;
    }

    if (uval == 0) {
        *--p = '0';
    } else {
        while (uval > 0) {
            int digit = uval % base;
            *--p = (digit < 10) ? '0' + digit : 'a' + (digit - 10);
            uval /= base;
        }
    }

    if (is_signed && value < 0)
        *--p = '-';

    size_t len = strlen(p);
    return print(p, len);
}

int printf(const char* restrict format, ...) {
    va_list parameters;
    va_start(parameters, format);

    int written = 0;

    while (*format != '\0') {
        size_t maxrem = INT_MAX - written;

        if (format[0] != '%' || format[1] == '%') {
            if (format[0] == '%')
                format++;
            size_t amount = 1;
            while (format[amount] && format[amount] != '%')
                amount++;
            if (maxrem < amount) {
                // TODO: Set errno to EOVERFLOW.
                return -1;
            }
            if (!print(format, amount))
                return -1;
            format += amount;
            written += amount;
            continue;
        }

        const char* format_begun_at = format++;

        if (*format == 'c') {
            format++;
            char c = (char) va_arg(parameters, int);
            if (!maxrem) {
                // TODO: Set errno to EOVERFLOW.
                return -1;
            }
            if (!print(&c, sizeof(c)))
                return -1;
            written++;
        } else if (*format == 's') {
            format++;
            const char* str = va_arg(parameters, const char*);
            size_t len = strlen(str);
            if (maxrem < len) {
                // TODO: Set errno to EOVERFLOW.
                return -1;
            }
            if (!print(str, len))
                return -1;
            written += len;
        } else if (*format == 'd' || *format == 'i') {
            format++;
            int val = va_arg(parameters, int);
            if (!print_number(val, 10, true))
                return -1;
        } else if (*format == 'u') {
            format++;
            unsigned int val = va_arg(parameters, unsigned int);
            if (!print_number(val, 10, false))
                return -1;
        } else if (*format == 'x') {
            format++;
            unsigned int val = va_arg(parameters, unsigned int);
            if (!print_number(val, 16, false))
                return -1;
        } else {
            // Unknown specifier → print it literally
            format = format_begun_at;
            size_t len = strlen(format);
            if (maxrem < len) {
                // TODO: Set errno to EOVERFLOW.
                return -1;
            }
            if (!print(format, len))
                return -1;
            written += len;
            format += len;
        }
    }

    va_end(parameters);
    return written;
}

