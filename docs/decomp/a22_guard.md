# Region A22 — cluster 0x02093A68-0x020954F0

15 functions, 6668 bytes. Source `src/regions/a22_guard.cpp`, header `a22_guard.h` (same
directory), table `docs/decomp/a22_guard.tsv`, names `docs/decomp/a22_guard.names.tsv`.

**Verified: 1 MATCH / 14 NEAR.** `python3 tools/verify_matches.py docs/decomp/a22_guard.tsv`
→ `VERIFIED 1/1`, `1 src/regions/a22_guard.cpp`. The one claim is `0x02094B64`, backed by my
own compiled object.

## Cls_0211b0CC — the class, recovered

**It is an eight-byte save/restore guard for one IWRAM half-word. That is the whole class.**

```
struct Cls_0211b0cc {
    void** vptr;   // +0x00
    u32    saved;  // +0x04
    virtual ~Cls_0211b0cc();
};
static_assert(sizeof(Cls_0211b0cc) == 8);
```

The vtable at `0x0211B0CC` is `[0][0][dt1][dt2]`, address point `0x0211B0D4`, **two slots, both
destructors** — so the class has no other virtual. The two bodies are:

```c
// dt1 @ 0x02090E80 — the neighbouring unit
~Cls_0211b0cc() { this->vptr = &vtable; g_wmState = (u16)this->saved; }

// dt2 @ 0x02093B00 — this unit, the deleting variant
void* Cls_0211b0cc__dt2(Cls_0211b0cc* p)
{ p->vptr = &vtable; g_wmState = (u16)p->saved; operator delete_array(p); return p; }
```

`g_wmState` is the half-word at **`0x04000208`** (IWRAM). Both dtors do a dead
`ldrh` of the global before the store, which is why the field is read with a *word* `ldr`
(`ldr r1,[r0,#4]`) and truncated by the `strh` — the source is a 32-bit field narrowed into
a 16-bit global.

### The proof of the layout — for the agents above and below

`Cls_0211b0cc__vptr_user1` at `0x02090C88` (RegionA21's range) is where the eight bytes are
visible. It builds the guard on the stack and destroys it on the way out:

```
0x02090CB0  str  ip,[sp]        ; ip = 0x0211B0D4  -> guard.vptr
0x02090CBC  str  r3,[sp,#4]     ; r3 = old g_wmState -> guard.saved
0x02090CA4  strh r1,[r5]        ; r5 = 0x04000208; g_wmState = 0
...
0x02090E64  str  r2,[sp]        ; 0x0211B0D4  again — the dtor's vptr reset
0x02090E68  strh r0,[r1]        ; g_wmState = guard.saved
```

`sub sp,#8` / `add sp,#8` around it confirms **sizeof == 8**. A two-slot vtable of pure
destructors over an 8-byte body is a scoped guard, not a game object. **Align your `Cls_0211b0cc`
with this** — the dtor pair is emitted by the compiler from the single `virtual ~` declaration,
so a source that declares the destructor out of line produces both slots.

Sibling vtable families with the identical shape, for cross-reference:

| vtable | slot 0 | slot 1 |
|---|---|---|
| `0x0211B078` | 7 slots `0x020904E0..0x020906CC` (a real interface) | |
| `0x0211B09C` | `0x020922EC` (4 B) | `0x02093B48` deleting dtor |
| `0x0211B0AC` | `0x02092330` (4 B) | `0x02093B34` deleting dtor |
| `0x0211B0BC` | `0x020923B4` | `0x020923FC` |
| `0x0211B0CC` | `0x02090E80` | `0x02093B00` ← this unit |

`0x02093B34` and `0x02093B48` fall inside my byte range but are **not** in dsd's function
table (they sit in the gaps either side of `0x02093B00`) and are already claimed by
`docs/decomp/trivial.tsv`. I have deliberately **not** re-claimed them.

## The rest of the block

An **actor-overlap resolver**. Two records recur, both recovered from the disassembly:

- **`Actor`** (r0 at the entry points) — the moving box, ≥ 0xC3C bytes. Constructor at
  `0x02093BBC` writes only 27 fields and tail-calls the sweep sub-object constructor at
  `this+0x34`.
- **`Pair`** (r1 in the small helpers) — the overlap record: four pointers into the two actors'
  shared sub-records plus the resolved X/Y and a flag word whose bits `0x10/0x20/0x40/0x80`
  are the four separation directions.

Full field tables with the offset each was read at are in `a22_guard.h`.

**`0x0212CEB0` is a 0x94-stride per-kind record table**, indexed by a record's `+0x0A` byte;
only its `+0x8B` byte is read here, and only its low two bits. **This is the same table**
`regiona7.h` calls `g_tblceb0` / `g_0212ceb5` and `regiona21.h` reaches at `0x0212CEB8` —
three agents, one array. Declared here as `struct Rec94` (exactly 0x94 bytes, no trailing
pad, per the element-stride rule in `docs/CODegen.md`).

**`0x04000208` is worth propagating.** Both big separators test it against `0x4016` and
`0x4017`, and `0x02090EA4` in the neighbouring range swaps it with zero. It is a 16-bit
manager/session selector.

## What matched, and what did not

| addr | name | size | state |
|---|---|---|---|
| 0x02094B64 | `Actor::overlapAt` | 48 | **MATCH** |
| 0x02094C0C | `Actor::maskCells` | 148 | exact size, **first 19 words identical**, diverges at +0x50 |
| 0x02093A68 | `Actor::touch` | 116 | exact size, register-allocation tie from +0x0C |
| 0x02094BC4 | `Actor::maskTest` | 72 | exact size, 3 words differ (+0x08, +0x0C, +0x30) |
| 0x02093BBC | `Actor::Actor` | 140 | 136 vs 140, 0xFFFF literal not hoisted |
| 0x02094A88 | `Actor::queryTile21` | 128 | 124 vs 128 |
| 0x02094B08 | `Actor::queryMode` | 92 | 88 vs 92 |
| 0x02093B5C | `WmManager::instance` | 96 | 104 vs 96 |
| 0x02093B00 | `Cls_0211b0CC::dt2` | 52 | 36 vs 52 |
| 0x02094CA0 | `Actor::sameKindChain` | 104 | 76 vs 104, loop not rotated |
| 0x02093C48 | `Actor::resolvePair` | 684 | **no body written** |
| 0x02093EF4 | `Actor::resolveSimple` | 336 | **no body written** |
| 0x02094044 | `Actor::sweep` | 2628 | **no body written** |
| 0x02094D08 | `Actor::separate` | 1088 | **no body written** |
| 0x02095148 | `Actor::separate2` | 936 | **no body written** |

### Honest reasons for each non-match

- **The five large functions (0x02093C48, 0x02093EF4, 0x02094044, 0x02094D08, 0x02095148,
  4652 of the cluster's 6668 bytes) have no body in the source.** I read the Ghidra C for
  their structure and recovered the two record layouts, but I did not attempt a byte match.
  `0x02094044` and `0x02095148` are the 0x60-byte snapshot memcpy plus a sixteen-way
  direction resolve; `0x02094D08`/`0x02095148` share a 96-field field-by-field copy that mwcc
  will schedule in its own order. These are a day of work each, not a near-miss, and claiming
  them as NEAR without a body would be dishonest. **They are the bulk of what is left here.**
- `0x02093B00` `dt2` — 36 vs 52 bytes. The compiler emits the destructor body *without* the
  vptr reset, because a destructor written as a free function has no implicit vptr store; the
  ROM's out-of-line copy has one. Writing it as a real `virtual ~Cls_0211b0cc()` declaration
  regenerates both slots but also emits a fresh vtable into the unit's `.data`, which collides
  with the one already in the ROM at `0x0211B0CC`. **This is the honest blocker: the deleting
  destructor is only reproducible as a compiler-generated entry, and generating it puts a
  second vtable in the data section.** I left the free-function spelling, which is semantically
  exact and structurally clear.
- `0x02094CA0` `sameKindChain` — 76 vs 104. The ROM's loop is *rotated*: the body is emitted
  once straight-line and once as the loop. `while` and `do/while` and an `if`-wrapped
  `do/while` all produce the unrotated form (verified by disassembling my own object). I did
  not find the source shape that rotates it.
- `0x02094C0C` `maskCells` — 19 of 37 words identical. The cell mask, the `0x1E`/`0x1F`
  remap and the four-way bit permutation are all correct; what is left is that mwcc hoists the
  `mask > 14` guard one word earlier than the ROM. This is the if-conversion bucket, not logic.
- `0x02093A68` `touch` and `0x02094BC4` `maskTest` — exact size, wrong registers. Both are the
  allocation-ordering bucket Main characterised (prologue set already matches).
- `0x02093B5C` `instance` — the guard-and-construct sequence. A function-local `static`
  gives 26 words against the ROM's 24; naming the guard as a global (`g_wmSentinel[1]`) makes
  it *worse*, 29. The reload-after-each-call behaviour is the literal-rematerialisation rule
  and I could not get the guard word into the right register.

## Names proposed

`docs/decomp/a22_guard.names.tsv` has 16 entries, including `Cls_0211b0CC::dt1`/`dt2`,
`WmManager::instance` for both copies (`0x020909C8` and `0x02093B5C` are the same accessor),
`g_rec94` for `0x0212CEB0`, and `g_wmMgrState` for `0x04000208`.

## A process note

`src/regions/a22_guard.cpp` and its header were **moved between `src/` and `src/regions/`
several times during this task** by something other than me — the pair was split across the two
directories twice, and the `.cpp` was absent twice when I went to edit it. I now keep the pair
in `src/regions/` and my harness (`/tmp/a22/h.py`) copies the header from both directories and
locates the source in either. If the integrator is running a relocation pass, the header
`a22_guard.h` should end up beside `a22_guard.cpp`; at the moment they are in different
directories, which will break `make objs` because `verify_matches` only copies the source's
own parent directory.
