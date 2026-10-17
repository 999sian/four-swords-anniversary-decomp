/* MSL wide-character stdio glue.  ROM range 0x020083d0..0x02008478
   (fwide, wmemcpy, wmemchr).  Owner: libc slice. */
#include "msl_stdio.h"

int fwide(FILE* file, int mode) {
    unsigned int orient;
    if (file == 0 || file->mode.file_kind == __closed_file)
        return 0;
    orient = file->mode.file_orientation;
    switch (orient) {
    case __unoriented:
        if (mode > 0)
            file->mode.file_orientation = __wide_oriented;
        else if (mode < 0)
            file->mode.file_orientation = __char_oriented;
        break;
    case __char_oriented:
        mode = -1;
        break;
    case __wide_oriented:
        mode = 1;
        break;
    }
    return mode;
}

wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, size_t n) {
    return memcpy(dst, src, n * sizeof(wchar_t));
}

wchar_t* wmemchr(const wchar_t* s, wchar_t c, size_t n) {
    if (n != 0) {
        do {
            if (*s == c)
                return (wchar_t*)s;
            s++;
        } while (--n);
    }
    return 0;
}
