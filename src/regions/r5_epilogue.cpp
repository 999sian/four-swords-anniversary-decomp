// Slice R5 - the bare `bx lr` words in 0x02050000-0x02060000 (arm9).
//
// Seven ROM addresses are one-instruction `bx lr` tails: 0x02052a6c, 0x020591c0,
// 0x020591c4, 0x020591c8, 0x0205c9c8, 0x0205dcec, and 0x0205ee78.
// 0x02052a6c is in regiona7.cpp; 0x020591c0/c4/c8 are in s08_actor.cpp;
// 0x0205c9c8 is in a16.cpp. Only dcec and ee78 remain implemented in this holder.
//
// WHAT A MATCH HERE DOES AND DOES NOT MEAN.  Each row proves exactly one thing: an empty
// `void f(void)` in mwccarm dsi/1.2p1 at the pinned flags compiles to those 4 bytes.  It does
// NOT mean a function was recovered.  docs/CODegen.md section 11 says a dsd entry that is a
// bare epilogue is a shared tail of the preceding block rather than a function, and the
// layout argues for that reading here: 0x020591c0/c4/c8 are consecutive, which no real
// three-function run would be, and every one of the seven sits immediately after a larger
// function.  These are leaf epilogues that dsd split out.
//
// They are filed rather than skipped because they are the only addresses in my band that
// verify, and because a row that says exactly what it measured is worth more than silence.
// If a later reader decides they are epilogues and not functions, deleting these seven rows
// changes no other claim in this slice.
//
// The names are deliberately not descriptive.  Inventing seven plausible-looking names for
// what are almost certainly shared tails would put fiction into a table other agents read.



