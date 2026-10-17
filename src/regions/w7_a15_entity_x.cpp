// Entity behaviour cluster 0x02069740..0x0206BA64 minus the carved unit 0x0206A0E4..0x0206AB6C
// (EntB_Enter/Tick/Start/Enter2/Spawn, src/regions/a15_entity.cpp). These functions sit in dsd gap
// objects, so this file is verified per function but never linked. Six cluster functions are
// byte-exact in src/regions/s10_*.cpp (0x02069740, 0x02069D64, 0x0206AE0C, 0x0206B000 and the
// page's 0x020692A8/0x0206930C/0x02069448) and are deliberately absent so the files do not
// overlap. EntB_Overlaps survives below as a local predicate of EntB_Build only -- it has no
// // rom: directive, so it is not a unit boundary and does not claim 0x0206B000.
//
// One 0x94-byte object (`Ent`, see a15_entity.h) is advanced by a state byte at +0x14 that
// selects a handler out of a per-class table; the handler bumps the state and rewrites the
// packed control word at +0x1C (a bitfield container, hence the constant bic/orr pairs), then
// calls one of two update entry points -- 0x020859E0 "load" with a per-state second argument,
// or 0x02085980 "tick" -- and finally 0x0204BE88 ("run the state table") once the global flag
// at 0x021349C8 says the object may advance.
//
// The class table lives at 0x0212CEB0: 148-byte records, four of them, and the same stride
// shows up as a 148-byte multiply all over the block.  0x0212C7C8 holds the live count.
#define EXTERN_C_DECL extern "C"

#include "a15_entity.h"

extern "C" void g_entSlots(...);

extern "C" void L_02085fac(...);

extern "C" void data_02115d6a(...);

extern "C" void Ent_RecalcBox(...);

extern "C" void data_020da940(...);

extern "C" void Func_02056f30(...);

extern "C" void A6_TileStore8(...);

extern "C" void En_fxTable(...);

extern "C" void L_02085fd0(...);

extern "C" void L_02089524(...);

extern "C" void data_020da7c0(...);

extern "C" void data_020da7b8(...);

extern "C" void data_020da7b0(...);

extern "C" void data_02115bdc(...);

extern "C" void data_02115bdf(...);

extern "C" void g_entTick(...);

extern "C" void data_02115d44(...);

extern "C" void En_dirtyByte(...);

extern "C" void En_slotA(...);

extern "C" void Msg_AddHp(...);

extern "C" void data_020da9cc(...);

extern "C" void F_02076858(...);

extern "C" void data_020da958(...);

extern "C" void data_020da960(...);

extern "C" void g_frameCounter(...);

extern "C" void A6_TileStore16(...);

extern "C" void data_02115c78(...);

extern "C" void Obj_Commit(...);

extern "C" void Ent_Free(...);

extern "C" void Obj_SetTile(...);

// --- game helpers (addresses from dsd/arm9/symbols.txt) -----------------------------------
EXTERN_C_DECL u32   Rand32(void);                            // 0x0208455C  RNG
EXTERN_C_DECL void  func_020859e0(Ent*, u8);                // 0x020859E0  thumb
EXTERN_C_DECL void  func_02085980(Ent*);                    // 0x02085980  thumb
EXTERN_C_DECL void  func_02085f80(s32);                     // 0x02085F80  thumb
EXTERN_C_DECL void  func_0204be88(Ent*);                    // 0x0204BE88
EXTERN_C_DECL void  func_0204fd40(Ent*);                    // 0x0204FD40
EXTERN_C_DECL void  func_0205031c(Ent*, Ent*);               // 0x0205031C
EXTERN_C_DECL void  func_02050390(Ent*, Ent*, s32, s32);    // 0x02050390
EXTERN_C_DECL void  func_02076fe0(s32);                     // 0x02076FE0
EXTERN_C_DECL s32   func_0202a728(s32);                     // 0x0202A728
EXTERN_C_DECL void  func_02029b38(s32);                     // 0x02029B38
EXTERN_C_DECL void  fn_0208366c(s32, u16, u16);             // 0x0208366C  thumb
EXTERN_C_DECL s32   fn_02083ed8(Ent*, void*);               // 0x02083ED8  thumb
EXTERN_C_DECL s32   fn_02083ca8(u16, u16);                  // 0x02083CA8  thumb

// --- global data --------------------------------------------------------------------------
EXTERN_C_DECL u8  g_021349c0[];   // 0x021349C0  [2] = class, [8] = run flag, [10] = step

// --- literal-pool data (the ROM reaches each of these through its own `ldr rX,=addr`) -------
EXTERN_C_DECL const s16  tbl_020D7E58[];   // 0x020D7E58
EXTERN_C_DECL u8        tbl_0212C7C8[];    // 0x0212C7C8 live count
EXTERN_C_DECL u8        tbl_0212CEB0[];    // 0x0212CEB0 (148-byte records)
EXTERN_C_DECL Ent*      tbl_0212CED8[];    // 0x0212CED8 (148-byte records)
EXTERN_C_DECL u32       tbl_02115D28[];    // 0x02115D28
EXTERN_C_DECL u32       tbl_02115D4C[];    // 0x02115D4C

static s32   EntB_Overlaps(Ent* e);
static void  EntC_Spawn(Ent* e);
static void  EntD_Sync(Ent* e);















s32 EntB_Overlaps(Ent* e) {
    s32 n = tbl_0212C7C8[0];
    for (s32 i = 0; i + 1 < n; i++) {
        Ent* g = (Ent*)(tbl_0212CEB0 + i * 148);
        if (fn_02083ed8(e, *(void**)(g + 0x28)) != 0)
            return 1;
    }
    return 0;
}










