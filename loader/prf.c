#include "prf.h"
#include "x86.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdarg.h>

void putc(char c)
{
    x86_video_wrt_tty(c, 0);
}

void puts(const char* str)
{
    while (*str)
    {
        putc(*str);
        str++;
    }
}

char* ulltoa(unsigned long long value, char *ptr, int base)
{
    unsigned long long t = 0, res = 0;
    unsigned long long tmp = value;
    int count = 0;

    if (NULL == ptr) return NULL;

    if (tmp == 0) count++;

    while (tmp > 0) {
        tmp /= base;
        count++;
    }

    ptr += count;
    *ptr = '\0';

    do {
        res = value - base * (t = value / base);

        if (res < 10)
            *--ptr = '0' + res;
        else if ((res >= 10) && (res < 16))
            *--ptr = 'a' - 10 + res;
    } while ((value = t) != 0);

    return ptr;
}

#define PRF_STATE_NORMAL        0
#define PRF_STATE_LEN           1
#define PRF_STATE_LEN_SHORT     2
#define PRF_STATE_LEN_LONG      3
#define PRF_STATE_SPEC          4

#define PRF_LEN_NORMAL          0
#define PRF_LEN_SHORT           1
#define PRF_LEN_SHORT_SHORT     2
#define PRF_LEN_LONG            3
#define PRF_LEN_LONG_LONG       4

void printf(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    int state = PRF_STATE_NORMAL;
    int len = PRF_LEN_NORMAL;
    int base = 10;
    bool sign = false;
    bool number = false;
    char buf[32];

    while (*fmt)
    {
        switch (state)
        {
        case PRF_STATE_NORMAL:
            if (*fmt == '%') state = PRF_STATE_LEN;
            else putc(*fmt);
            break;
        
        case PRF_STATE_LEN:
            if (*fmt == 'h')
            {
                len = PRF_LEN_SHORT;
                state = PRF_STATE_LEN_SHORT;
            }
            else if (*fmt == 'l')
            {
                len = PRF_LEN_LONG;
                state = PRF_STATE_LEN_LONG;
            }
            else goto STATE_SPEC;
            break;

        case PRF_STATE_LEN_SHORT:
            if (*fmt == 'h')
            {
                len = PRF_LEN_SHORT_SHORT;
                state = PRF_STATE_SPEC;
            }
            else goto STATE_SPEC;
            break;

        case PRF_STATE_LEN_LONG:
            if (*fmt == 'l')
            {
                len = PRF_LEN_LONG_LONG;
                state = PRF_STATE_SPEC;
            }
            else goto STATE_SPEC;
            break;

        case PRF_STATE_SPEC:
        STATE_SPEC:
            switch (*fmt)
            {
            case 'c':
                putc((char)va_arg(args, int));
                break;
            
            case 's':
                puts(va_arg(args, const char*));
                break;

            case '%':
                putc('%');
                break;

            case 'd':
            case 'i':
                base = 10; sign = true; number = true;
                break;

            case 'u':
                base = 10; sign = false; number = true;
                break;

            case 'X':
            case 'x':
            case 'p':
                base = 16; sign = false; number = true;
                break;

            case 'o':
                base = 8; sign = false; number = true;
                break;
            }

            if (number)
            {
                if (sign)
                {
                    long long n;

                    switch (len)
                    {
                    case PRF_LEN_SHORT_SHORT:
                    case PRF_LEN_SHORT:
                    case PRF_LEN_NORMAL:
                        n = va_arg(args, int);
                        break;

                    case PRF_LEN_LONG:
                        n = va_arg(args, long);
                        break;

                    case PRF_LEN_LONG_LONG:
                        n = va_arg(args, long long);
                        break;
                    }

                    if (n >= 0)
                    {
                        puts(ulltoa(n, buf, base));
                    }
                    else
                    {
                        *buf = '-';
                        char* tmp = ulltoa((unsigned long long)-n, (buf + 1), base);
                        puts((tmp - 1));
                    }
                }
                else
                {
                    unsigned long long n;

                    switch (len)
                    {
                    case PRF_LEN_SHORT_SHORT:
                    case PRF_LEN_SHORT:
                    case PRF_LEN_NORMAL:
                        n = va_arg(args, unsigned int);
                        break;

                    case PRF_LEN_LONG:
                        n = va_arg(args, unsigned long);
                        break;

                    case PRF_LEN_LONG_LONG:
                        n = va_arg(args, unsigned long long);
                        break;
                    }

                    puts(ulltoa(n, buf, base));
                }
            }

            state = PRF_STATE_NORMAL;
            len = PRF_LEN_NORMAL;
            base = 10;
            sign = false;
            number = false;

            break;
        }

        fmt++;
    }

    va_end(args);
}