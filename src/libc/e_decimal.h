/* MSL ansi_fp.h decimal/decform types (double -> decimal string engine). */
#ifndef E_DECIMAL_H
#define E_DECIMAL_H

#define SIGDIGLEN 32

typedef struct {
    char sign;              /* 0x00 */
    short exp;              /* 0x02 */
    struct {
        unsigned char length; /* 0x04 */
        unsigned char text[SIGDIGLEN]; /* 0x05 */
    } sig;
} decimal;                  /* 0x26 bytes */

typedef struct {
    char style;             /* 0x00 */
    short digits;           /* 0x02 */
} decform;

#endif
