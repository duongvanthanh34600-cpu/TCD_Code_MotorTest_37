#ifndef __PRINTF_H
#define __PRINTF_H


#include "stdio.h"	
#include "stm32f4xx_conf.h"
#include "sys.h" 
#include "string.h" 
#include "stdarg.h"


#define ZEROPAD    1        /* pad with zero */
#define SIGN    2        /* unsigned/signed long */
#define PLUS    4        /* show plus */
#define SPACE    8        /* space if plus */
#define LEFT    16        /* left justified */
#define SMALL    32        /* Must be 32 == 0x20 */
#define SPECIAL    64        /* 0x */


#define __do_div(n, base) ({ \
int __res; \
__res = ((unsigned long) n) % (unsigned) base; \
n = ((unsigned long) n) / (unsigned) base; \
__res; })


/*

#define __do_div(n, base) 
{
    int __res; 
    __res = ((unsigned long) n) % (unsigned) base; 
    n = ((unsigned long) n) / (unsigned) base; __res; 
}

//*/


u8 __strlen(const char *str, int precision);
static int skip_atoi(const char **s);
static char *number(char *str, long num, int base, int size, int precision, int type);
int vsprintf(char *buf, const char *fmt, va_list args);
int sprintf(char *buf, const char *fmt, ...);
int myprintf(const char *fmt, ...);

#endif
