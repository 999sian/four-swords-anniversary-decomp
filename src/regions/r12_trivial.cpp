// R12 - empty-leaf ARM9 functions in 0x02060000-0x02070000 that no docs/decomp/*.tsv rowed.
//
// All are the same shape: a single `bx lr` (0xe12fff1e) and nothing else -- an empty leaf.
// At the pinned flags mwcc emits `bx lr` for an empty `void f()` and nothing else (it never
// emits `push {lr}; pop {pc}` at -O4,p), so an empty body is the whole function.
//
// They are not padding. Each sits at a dsd function-symbol boundary immediately before a
// real function. They read as the base class's do-nothing virtuals. The two at
// 0x02064bec/0x02064bf0 live in their carved unit, src/regions/regiona18.cpp.
//
// ponytail: no header, no struct, no externs. Empty bodies need no declarations, and a
// struct here would assert nothing that the empty body does not already pin.
extern "C" {



// rom: 0x0206bab8 EntBase_Noop5
void EntBase_Noop5(void) {}


}
