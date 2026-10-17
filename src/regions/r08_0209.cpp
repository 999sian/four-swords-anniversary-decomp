// Band 0x02090C88-0x0209FFEC -- R8's slice of the 0x0209XXXX region.
//
// Only the shared base typedefs come from the header; every record layout, data global and
// callee prototype is declared locally under an r08 prefix so this file cannot collide with
// another band's names.  See docs/CODegen.md for the codegen findings the sources are written
// against.
#include "r08_0209.h"

// --- 4-byte leaf no-ops: `bx lr`, which is what an empty void function is at -O4,p ------------
// (docs/CODegen.md 9: a void f() is always `bx lr`, never push/pop.)
void r08_0209a65c(void) {}
