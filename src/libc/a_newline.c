/* MSL newline-conversion hooks.  ROM range 0x020056e8..0x020056ec.
   On this target both hooks are empty (the stream is always binary);
   `__fwrite` still calls through to them.  Owner: libc slice. */
#include "msl_stdio.h"

void __convert_from_newlines(unsigned char* buf, size_t* n) {
}
