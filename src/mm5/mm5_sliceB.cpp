// Slice B: 0x02078A90 .. 0x02079370
// 0x02078A90  refresh the BG3 tile/palette slots for the active file
// 0x02078C80  per-slot icon/object assignment for the file-select screen
// 0x02078F6C  screen (re)start
// 0x02079008  create the file-select cursor
// 0x02079090  30-frame countdown tick
// 0x02079194  4-way phase machine on g_0212C4DC
#define EXTERN_C_DECL extern "C"

#include "mm5.h"
#include "../region.h"

extern "C" void Actor_ClearSlotFlags(...);

extern "C" void Ent_Free(...);

extern "C" u32 data_021167c4[];                            // 0x021167C4  tile-bank ids, u32-indexed
extern "C" u8 data_02140fa0[];
extern "C" u8 data_02148fa0[];
extern "C" u8 data_02150fa0[];
extern "C" u32 L_0208455c(void);                           // Rand32 (Thumb)
extern "C" void L_020845b0(u32, u32, u16);                 // Thumb copy (inside Rand32 dsd range)

extern "C" void Msg_ClearBank(...);

extern "C" void a5_sound(...);
extern "C" void func_0207ad60(...);


EXTERN_C_DECL u32 F_02076858(u32, int, int);    // 0x02076858  object setter, returns the object
EXTERN_C_DECL int _Z11Game_IsBusyv(void);        // 0x0208DE54
EXTERN_C_DECL void func_02076FE0(int);           // 0x02076FE0
EXTERN_C_DECL void func_02079068(void);          // 0x02079068  (defined below, called before it)

// Direct-address aliases: mm5.h declares these as pointers, but the ROM addresses the
// blocks themselves (literal-pool address + immediate offset, never a pointer load).
extern "C" u8 data_02171d58[];                             // 0x02171D58  UI/widget block (symbol-less; LCF alias)
struct LayoutBlock {                     // 0x02116720, named object so the four stores below
	u8 pad_00[0xA4];                   // share the flag-word load with the entry test
	void* vram_a4;                     // +0xA4  0x02148FA0 + 0x2000
	u8    pad_a8[0x04];
	void* vram_ac;                     // +0xAC  0x02140FA0 + 0x4000
	u8    pad_b0[0x0C];
	void* vram_bc;                     // +0xBC  0x02148FA0 + 0x4000
	u8    pad_c0[0x0C];
	void* vram_cc;                     // +0xCC  0x02150FA0 + 0x4000
};
extern "C" LayoutBlock g_layoutBlock;                       // 0x02116720  layout block
struct FileFlag { u32 lo; u32 hi; };                        // 8-byte stride
extern "C" FileFlag data_0212c7f0[];                        // 0x0212C7F0  per-file flag array (LCF alias)
extern "C" u8  data_0212c504;                              // 0x0212C504  index into the flag array (LCF alias)
extern "C" u8  data_0212c4dc;                              // 0x0212C4DC  mode-5 top-level phase (LCF alias)
extern "C" u32 data_0212c648;                              // 0x0212C648  (LCF alias)
extern "C" u8 g_fileRecordsRaw[];                           // 0x0212C7C8  per-file record array
struct WidgetBlock {                     // 0x02171D58
	u8 pad_00[0x20];
	u32 init_flag;                      // +0x20  bit 0: VRAM banks published
};
extern "C" WidgetBlock g_widgetBlock;
struct ModeState5 { u8 b0, b1, b2, b3; u16 timer; u16 t6; u8 b8, b9, ba; u8 pad_b[0x26 - 0xb]; s16 s26; };
extern "C" ModeState5 data_021349c0;                       // 0x021349C0  mode-5 timers/flags (LCF alias)
extern "C" s16 data_021349e6;                              // 0x021349E6  == data_021349c0.s26, written through its own symbol
extern "C" void func_020830ec(void*);                      // 0x020830EC  Thumb; consumes the screen object
extern "C" void* (*g_0212c564)(void);                      // 0x0212C564  current screen-object getter
extern "C" u8 data_0212c7c8[];                             // 0x0212C7C8  file-record block (LCF alias)
// The object handed out by func_0206858(0x46, ...).  Only the members this
// slice touches are named; the rest is padding.
struct Obj70 {
	u32 unk_00;
	u8  unk_04[0x17];
	u8  unk_1B;
	u32 unk_1C;
	u8  unk_20[0x12];
	u16 unk_32;
	u16 unk_34;
	u16 unk_36;
};

// rom: 0x02078A90 func_02078A90 (FileSlot_RefreshBgSlots)
EXTERN_C_DECL void func_02078A90(int bank) {
	u32 flags;
	u32 bit8;

	switch (bank) {
	case 0:
	case 1:
	case 2:
	case 3:
	case 6:
	common:
		flags = data_0212c7f0[data_0212c504].lo;
		bit8 = flags & 0x800;
		if (!bit8 && !(flags & 0x8000)) {
			func_02078638(0x1C4, 0x2000);
			return;
		}
		if (bit8 && !(flags & 0x8000)) {
			func_02078638(0x1C5, 0x2000);
			return;
		}
		if (!bit8 && (flags & 0x8000)) {
			func_02078638(0x1C7, 0x2000);
			return;
		}
		if (!bit8) {
			return;
		}
		if (!(flags & 0x8000)) {
			return;
		}
		func_02078638(0x1C8, 0x2000);
		return;

	case 4:
		GetGlobalContext();
		if (_Z11Game_IsBusyv() != 0 && data_0212c504 != 0) {
			flags = data_0212c7f0[data_0212c504].lo;
			bit8 = flags & 0x800;
			if (!bit8 && !(flags & 0x8000)) {
				func_02078638(0x1C4, 0x2000);
				return;
			}
			if (bit8 && !(flags & 0x8000)) {
				func_02078638(0x1C6, 0x2000);
				return;
			}
			if (!bit8 && (flags & 0x8000)) {
				func_02078638(0x1C7, 0x2000);
				return;
			}
			if (!bit8) {
				return;
			}
			if (!(flags & 0x8000)) {
				return;
			}
			func_02078638(0x1C9, 0x2000);
			return;
		}
		if (!(data_0212c7f0[data_0212c504].lo & 0x8000)) {
			func_02078638(0x1C6, 0x2000);
			return;
		}
		func_02078638(0x1C9, 0x2000);
		return;

	case 5:
		GetGlobalContext();
		if (_Z11Game_IsBusyv() != 0 && data_0212c504 != 0) {
			goto common;
		}
		if (!(data_0212c7f0[data_0212c504].lo & 0x800)) {
			func_02078638(0x1C7, 0x2000);
			return;
		}
		func_02078638(0x1C8, 0x2000);
		return;
	}
}



// rom: 0x02078c80 func_02078c80 (FileSlot_AssignIcons)
extern "C" void func_02078c80(int slot, int quiet)
{
    int id = 0x46;
    u32 f = *(u32*)(data_02171d58 + 0x20);
    if (!(f & 1)) {
        g_layoutBlock.vram_a4 = (void*)((u32)data_02148fa0 + 0x2000);
        g_layoutBlock.vram_ac = (void*)((u32)data_02140fa0 + 0x4000);
        g_layoutBlock.vram_bc = (void*)((u32)data_02148fa0 + 0x4000);
        g_layoutBlock.vram_cc = (void*)((u32)data_02150fa0 + 0x4000);
        *(u32*)(data_02171d58 + 0x20) = f | 1;
    }
    L_020845b0(0x6404000, data_021167c4[slot * 2], (u16)data_021167c4[slot * 2 + 1]);
    if (quiet == 0) a5_sound(0x80020000);
    switch (slot) {
    case 0:
        func_02078A90(slot);
        F_02076858(id, 8, slot);
        F_02076858(id, 9, slot);
        if (quiet == 0) a5_sound(0x1b8);
        return;
    case 1:
        func_02078A90(slot);
        F_02076858(id, 0xa, slot);
        F_02076858(id, 0xe, slot);
        F_02076858(id, 0x13, slot);
        if (quiet == 0) a5_sound(0x1b5);
        return;
    case 2:
        func_02078A90(slot);
        F_02076858(id, 0xc, slot);
        F_02076858(id, 0x10, slot);
        if (quiet == 0) a5_sound(0x1b4);
        return;
    case 3:
        func_02078A90(slot);
        F_02076858(id, 0xd, slot);
        F_02076858(id, 0xf, slot);
        F_02076858(id, 0x12, slot);
        if (quiet == 0) a5_sound(0x1b6);
        return;
    case 4:
        if (data_0212c7f0[data_0212c504].lo & 0x800) {
            *(u32*)(data_02171d58 + 0x10) = 0;
            F_02076858(id, 0x16, slot);
            F_02076858(id, 0x21, 0);
        }
        if (quiet == 0) a5_sound(0x1ea);
        return;
    case 5:
        func_02078A90(slot);
        if (data_0212c7f0[data_0212c504].lo & 0x8000) {
            F_02076858(id, 0x17, slot);
            F_02076858(id, 0x21, 1);
        }
        if (quiet == 0) a5_sound((L_0208455c() & 3) + 0x1b4);
        return;
    case 6:
        func_02078A90(slot);
        F_02076858(id, 0x11, slot);
        F_02076858(id, 0x21, 2);
        if (quiet == 0) a5_sound(0x1b7);
        return;
    }
}

// rom: 0x02078F6C func_02078F6C (FileSelect_Start)
EXTERN_C_DECL void func_02078F6C(int arg0) {
	u32 obj;

	func_02078c80(*(u8 *)((u8 *)GetGlobalContext() + 0xCB0), arg0);
	obj = F_02076858(0x46, 6, *(u8 *)((u8 *)GetGlobalContext() + 0xCB0));
	obj = F_02076858(0x46, 7, 0);
	data_0212c648 = obj;
	*(u32 *)(data_02171d58 + 8) = obj;
	data_0212c4dc = 0;
	g_mode500 = 4;
	if (data_0212c504 != 0) {
		func_02079008();
	} else {
		func_02079068();
	}
}

// rom: 0x02079008 func_02079008 (FileSelect_MakeCursor)
EXTERN_C_DECL void func_02079008(void) {
	if (*(u32 *)(data_02171d58 + 0x14) != 0) {
		return;
	}
	*(u32 *)(data_02171d58 + 0x14) = F_02076858(0x46, 5, 0);
	*(u16 *)(*(u32 *)(data_02171d58 + 0x14) + 0x32) = 0x78;
	*(u16 *)(*(u32 *)(data_02171d58 + 0x14) + 0x36) = 0x50;
	*(u8 *)(*(u32 *)(data_02171d58 + 0x14) + 0x1B) = 0x4E;
	*(u32 *)(*(u32 *)(data_02171d58 + 0x14) + 0x1C) &= ~0xF0000;
}

// rom: 0x02079068 func_02079068
extern "C" void func_02079068(void)
{
    if (*(u32*)(data_02171d58 + 0x14) != 0) {
        Ent_Free(*(u32*)(data_02171d58 + 0x14));
        *(u32*)(data_02171d58 + 0x14) = 0;
    }
}

// rom: 0x02079090 func_02079090 (FileSelect_CountdownTick)
extern "C" void func_02079090(void)
{
    if (--data_021349c0.timer == 0) {
        Actor_ClearSlotFlags();
        if (data_021349c0.ba != 0) {
            vu16* bg = &g_0212C75C;
            bg[0] |= 0x4200;
            bg[0x30] = 0x3d3f;
            bg[0x31] = 0x3f;
            bg[0x2d] = 0x78;
            bg[0x2f] = 0xa0;
            *(u32*)(data_02171d58 + 0xc) = F_02076858(0x46, 2, 0);
            *(u32*)(data_02171d58 + 0x1c) = F_02076858(0x46, 3, 0);
            data_0212c648 = F_02076858(0x46, 4, 0);
            data_021349c0.timer = 0x1e;
            g_mode500 = 3;
        } else {
            Msg_ClearBank(5);
            func_02078F6C(0);
        }
    }
    func_020830ec(g_0212c564());
}

// rom: 0x02079194 func_02079194 (FileSelect_PhaseMachine)
extern "C" void func_02079194(void)
{
    u8 phase = data_0212c4dc;
    switch (phase) {
    case 0:
        if (--data_021349c0.timer == 0) {
            u8 n = data_0212c7c8[0];
            u8 i;
            for (i = 0; i < n; i++) {
                if (!(*(u32*)(data_0212c7c8 + data_0212c504 * 8 + 0x28) & 8))
                    break;
            }
            if (i != n)
                a5_sound(0x20);
            data_0212c4dc++;
        }
        break;
    case 1:
        if (data_021349c0.s26 > 0) {
            *(s16*)&data_021349e6 -= 4;
        } else {
            data_021349c0.s26 = 0;
            g_0212C75C &= 0xbfff;
            data_0212c4dc = phase + 1;
            data_021349c0.timer = 0x1e;
        }
        break;
    case 2:
        if (--data_021349c0.timer == 0) {
            u8 idx = data_0212c504;
            u32 f = data_0212c7f0[idx].lo;
            if (!(f & 0x400000)) {
                data_021349c0.timer = 0;
                data_0212c4dc = 0;
                data_021349c0.t6 = 0;
                g_mode500 = 8;
                data_0212c7f0[idx].lo = f | 0x400000;
                Msg_ClearBank(5);
            } else {
                Msg_ClearBank(5);
                func_02078F6C(0);
                return;
            }
        }
        break;
    case 3:
        if (--data_021349c0.timer == 0) {
            Msg_ClearBank(5);
            func_02078F6C(0);
            return;
        }
        break;
    }
    func_0207ad60();
    func_020830ec(g_0212c564());
}
