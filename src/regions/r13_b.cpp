// Region R13 group B -- the two functions assigned to this unit.
//
//   0x02005084  NitroMain   1004 B  arm  -- NOT reconstructed here.
//   0x02005cc0  mbstowcs     136 B  arm  -- promoted to src/libc/a_wcs.c (its delinks unit).
//
// 0x02005084 carries a NEAR row in docs/decomp/main.tsv sourced from src/main.cpp, so per
// docs/PROMOTION_POLICY.md it is prior work in a file this unit does not own; it is not claimed
// here and no second row is opened for it.  The SDK start-up chain that R13 describes as "the
// largest thing in the group" is that same function.
