// Region R13, group E -- the libc routine at 0x02008280.
//
//   0x02008280  strcpy   200 B  arm
//
// (printf, 0x02007f58, moved into its carved unit src/libc/printf_pub.c.)
//
// It sits in the same MSL_C block as the rest of the narrow stdio/string code and is
// re-derived here rather than transcribed.  Name and size come from dsd/arm9/symbols.txt;
// the 0xfefefeff / 0x80808080 word loop is the CodeWarrior idiom documented in
// src/libc/libc_string.c.
//
// strcpy: reproduces at the ROM's exact 200 bytes; the only residue is the destination
// register of the zero-detect `and`/`tst` in the word loop (noted at the definition).
//
// Self-contained on purpose: this band's units are compiled without the libc include path,
// so every type the ROM needs is declared here at the width the instructions actually use.

typedef unsigned int u32;

// The ROM exports both under their C names; this unit is C++.
#define EXTERN_C_DECL extern "C"

/* CodeWarrior's word-at-a-time copy: align the two pointers, byte-copy until they agree
   mod 4, then a 0xfefefeff / 0x80808080 zero-detect word loop, then a byte tail.

   NEAR, 198 of 200 bytes: the word loop's zero test computes `(w + 0xfefefeff) & ~w` into
   the register holding the sum, the ROM keeps it in the register holding `~w`.  Source
   operand order fixes the destination but reorders the `add`/`mvn` pair, so no single
   spelling of the test reaches both at once:
     (w + 0xfefefeff) & ~w & mask -> add, mvn, and-sum   (destination wrong)
     ~w & (w + 0xfefefeff) & mask -> mvn, add, and-notw  (order wrong)
   The same source at the first test site reproduces the ROM exactly, so the residue is a
   register-allocation tie at one site, not a semantic difference. */
EXTERN_C_DECL char* strcpy(char* dest, const char* src) {
    unsigned char* d = (unsigned char*)dest;
    const unsigned char* s = (const unsigned char*)src;
    unsigned char* du = (unsigned char*)dest;
    const unsigned char* su = (const unsigned char*)src;
    int n = (int)((u32)s & 3u);
    u32 w;

    if (((u32)dest & 3u) != (u32)n)
        goto tail;

    if (n != 0) {
        if ((*du = *su) == 0)
            return dest;
        n = 3 - n;
        if (n != 0) {
            do {
                if ((*++d = *++s) == 0)
                    return dest;
            } while (--n);
        }
        d++;
        s++;
    }

    w = *(const u32*)s;
    if (((w + 0xfefefeffu) & ~w & 0x80808080u) != 0)
        goto tail;
    /* The `u32*` cast is what stops mwcc folding this back into a plain `d -= 4`. */
    d = (unsigned char*)((u32*)d - 1);
    do {
        d += 4;
        *(u32*)d = w;
        s += 4;
        w = *(const u32*)s;
    } while (((w + 0xfefefeffu) & ~w & 0x80808080u) == 0);
    d += 4;

tail:
    if ((*d = *s) == 0)
        return dest;
    while ((*++d = *++s) != 0)
        ;
    return dest;
}
