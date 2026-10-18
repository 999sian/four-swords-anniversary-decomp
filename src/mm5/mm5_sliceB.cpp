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

// ============================================================================
// Data Structures & Global State Views
// ============================================================================

// UI object (size 0x80) allocated by F_02076858(0x46, ...)
struct Obj70 {
	/* 0x00 */ u32 unk_00;
	/* 0x04 */ u8  unk_04[0x17];
	/* 0x1B */ u8  spriteBank;     // +0x1B  Sprite graphics bank ID
	/* 0x1C */ u32 attrFlags;      // +0x1C  OAM / render attribute flags
	/* 0x20 */ u8  unk_20[0x12];
	/* 0x32 */ u16 pixelX;         // +0x32  Screen X coordinate
	/* 0x34 */ u16 unk_34;
	/* 0x36 */ u16 pixelY;         // +0x36  Screen Y coordinate
};

// Layout VRAM pointer table at 0x02116720
struct LayoutBlock {
	/* 0x00 */ u8    pad_00[0xA4];
	/* 0xA4 */ void* vram_a4;      // +0xA4  0x02148FA0 + 0x2000
	/* 0xA8 */ u8    pad_a8[0x04];
	/* 0xAC */ void* vram_ac;      // +0xAC  0x02140FA0 + 0x4000
	/* 0xB0 */ u8    pad_b0[0x0C];
	/* 0xBC */ void* vram_bc;      // +0xBC  0x02148FA0 + 0x4000
	/* 0xC0 */ u8    pad_c0[0x0C];
	/* 0xCC */ void* vram_cc;      // +0xCC  0x02150FA0 + 0x4000
};
extern "C" LayoutBlock g_layoutBlock;                       // 0x02116720

// Per-file 64-bit flag entry at 0x0212C7F0 (8-byte stride)
struct FileFlag {
	/* 0x00 */ u32 lo;
	/* 0x04 */ u32 hi;
};
extern "C" FileFlag data_0212c7f0[];                        // 0x0212C7F0  per-file flag array
extern "C" u8       data_0212c504;                          // 0x0212C504  active file slot index
extern "C" u8       data_0212c4dc;                          // 0x0212C4DC  mode-5 top-level phase
extern "C" u32      data_0212c648;                          // 0x0212C648  active screen object

// Per-file record block at 0x0212C7C8 (embeds 0x0212C7F0 at +0x28)
struct FileRecordBlock {
	/* 0x00 */ u8       count;     // +0x00  active player/file count
	/* 0x01 */ u8       pad_01[0x27];
	/* 0x28 */ FileFlag slots[4];  // +0x28  per-file flag entries (0x0212C7F0)
};
extern "C" FileRecordBlock data_0212c7c8;                   // 0x0212C7C8

// File-select UI widget state block at 0x02171D58
struct WidgetBlock {
	/* 0x00 */ u8     pad_00[0x08];
	/* 0x08 */ u32    headerObj;    // +0x08  top banner UI object
	/* 0x0C */ u32    panelObjA;    // +0x0C  left/upper panel object
	/* 0x10 */ u32    subSlotState; // +0x10  slot-4 sub-state
	/* 0x14 */ Obj70* cursorObj;    // +0x14  file-select cursor object
	/* 0x18 */ u8     pad_18[0x04];
	/* 0x1C */ u32    panelObjB;    // +0x1C  right/lower panel object
	/* 0x20 */ u32    initFlags;    // +0x20  bit 0: VRAM banks published
};
extern "C" WidgetBlock data_02171d58;                       // 0x02171D58

// Mode-5 timer and transition state block at 0x021349C0
struct ModeState5 {
	/* 0x00 */ u8  b0, b1, b2, b3;
	/* 0x04 */ u16 timer;          // +0x04  frame countdown timer
	/* 0x06 */ u16 t6;             // +0x06  secondary timer
	/* 0x08 */ u8  b8, b9, ba;     // +0x0A  ba: transition mode selector
	/* 0x0B */ u8  pad_0b[0x26 - 0x0B];
	/* 0x26 */ s16 s26;            // +0x26  scroll/fade offset
};
extern "C" ModeState5 data_021349c0;                        // 0x021349C0
extern "C" s16        data_021349e6;                        // 0x021349E6  alias of data_021349c0.s26
extern "C" void            func_020830ec(void*);            // 0x020830EC  Thumb; consumes screen object
extern "C" void*           (*g_0212c564)(void);             // 0x0212C564  current screen-object getter

// GlobalContext view for file-select slot index at +0xCB0
struct Mm5GlobalContext {
	/* 0x000 */ u8 pad_000[0xCB0];
	/* 0xCB0 */ u8 selectedSlot;   // +0xCB0  active file-select slot
};

enum FileSelectConstants {
	FILE_UI_OBJ_ID        = 0x46,
	FILE_FLAG_CLEAR_A     = 0x00000800,
	FILE_FLAG_CLEAR_B     = 0x00008000,
	FILE_FLAG_INTRO_SEEN  = 0x00400000,
	BG_REG_DISPCNT        = 0,
	BG_REG_WIN0V          = 45,
	BG_REG_WIN0H          = 47,
	BG_REG_WININ          = 48,
	BG_REG_WINOUT         = 49,
};

// Descriptive function symbol aliases
#define FileSlot_RefreshBgSlots func_02078A90
#define FileSlot_AssignIcons    func_02078c80
#define FileSelect_Start        func_02078F6C
#define FileSelect_MakeCursor   func_02079008
#define FileSelect_FreeCursor   func_02079068
#define FileSelect_CountdownTick func_02079090
#define FileSelect_PhaseMachine func_02079194

// rom: 0x02078A90 func_02078A90 (FileSlot_RefreshBgSlots)
EXTERN_C_DECL void FileSlot_RefreshBgSlots(int bank) {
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
extern "C" void FileSlot_AssignIcons(int slot, int quiet)
{
    int id = FILE_UI_OBJ_ID;
    u32 f = data_02171d58.initFlags;
    if (!(f & 1)) {
        g_layoutBlock.vram_a4 = (void*)((u32)data_02148fa0 + 0x2000);
        g_layoutBlock.vram_ac = (void*)((u32)data_02140fa0 + 0x4000);
        g_layoutBlock.vram_bc = (void*)((u32)data_02148fa0 + 0x4000);
        g_layoutBlock.vram_cc = (void*)((u32)data_02150fa0 + 0x4000);
        data_02171d58.initFlags = f | 1;
    }
    L_020845b0(0x6404000, data_021167c4[slot * 2], (u16)data_021167c4[slot * 2 + 1]);
    if (quiet == 0) a5_sound(0x80020000);
    switch (slot) {
    case 0:
        FileSlot_RefreshBgSlots(slot);
        F_02076858(id, 8, slot);
        F_02076858(id, 9, slot);
        if (quiet == 0) a5_sound(0x1b8);
        return;
    case 1:
        FileSlot_RefreshBgSlots(slot);
        F_02076858(id, 0xa, slot);
        F_02076858(id, 0xe, slot);
        F_02076858(id, 0x13, slot);
        if (quiet == 0) a5_sound(0x1b5);
        return;
    case 2:
        FileSlot_RefreshBgSlots(slot);
        F_02076858(id, 0xc, slot);
        F_02076858(id, 0x10, slot);
        if (quiet == 0) a5_sound(0x1b4);
        return;
    case 3:
        FileSlot_RefreshBgSlots(slot);
        F_02076858(id, 0xd, slot);
        F_02076858(id, 0xf, slot);
        F_02076858(id, 0x12, slot);
        if (quiet == 0) a5_sound(0x1b6);
        return;
    case 4:
        if (data_0212c7f0[data_0212c504].lo & FILE_FLAG_CLEAR_A) {
            data_02171d58.subSlotState = 0;
            F_02076858(id, 0x16, slot);
            F_02076858(id, 0x21, 0);
        }
        if (quiet == 0) a5_sound(0x1ea);
        return;
    case 5:
        FileSlot_RefreshBgSlots(slot);
        if (data_0212c7f0[data_0212c504].lo & FILE_FLAG_CLEAR_B) {
            F_02076858(id, 0x17, slot);
            F_02076858(id, 0x21, 1);
        }
        if (quiet == 0) a5_sound((L_0208455c() & 3) + 0x1b4);
        return;
    case 6:
        FileSlot_RefreshBgSlots(slot);
        F_02076858(id, 0x11, slot);
        F_02076858(id, 0x21, 2);
        if (quiet == 0) a5_sound(0x1b7);
        return;
    }
}

// rom: 0x02078F6C func_02078F6C (FileSelect_Start)
EXTERN_C_DECL void FileSelect_Start(int arg0) {
	u32 obj;

	FileSlot_AssignIcons(((Mm5GlobalContext *)GetGlobalContext())->selectedSlot, arg0);
	obj = F_02076858(FILE_UI_OBJ_ID, 6, ((Mm5GlobalContext *)GetGlobalContext())->selectedSlot);
	obj = F_02076858(FILE_UI_OBJ_ID, 7, 0);
	data_0212c648 = obj;
	data_02171d58.headerObj = obj;
	data_0212c4dc = 0;
	g_mode500 = 4;
	if (data_0212c504 != 0) {
		FileSelect_MakeCursor();
	} else {
		FileSelect_FreeCursor();
	}
}

// rom: 0x02079008 func_02079008 (FileSelect_MakeCursor)
EXTERN_C_DECL void FileSelect_MakeCursor(void) {
	if (data_02171d58.cursorObj != 0) {
		return;
	}
	data_02171d58.cursorObj = (Obj70 *)F_02076858(FILE_UI_OBJ_ID, 5, 0);
	data_02171d58.cursorObj->pixelX = 0x78;
	data_02171d58.cursorObj->pixelY = 0x50;
	data_02171d58.cursorObj->spriteBank = 0x4E;
	data_02171d58.cursorObj->attrFlags &= ~0xF0000;
}

// rom: 0x02079068 func_02079068 (FileSelect_FreeCursor)
extern "C" void FileSelect_FreeCursor(void)
{
    if (data_02171d58.cursorObj != 0) {
        Ent_Free(data_02171d58.cursorObj);
        data_02171d58.cursorObj = 0;
    }
}

// rom: 0x02079090 func_02079090 (FileSelect_CountdownTick)
extern "C" void FileSelect_CountdownTick(void)
{
    if (--data_021349c0.timer == 0) {
        Actor_ClearSlotFlags();
        if (data_021349c0.ba != 0) {
            vu16* bg = &g_0212C75C;
            bg[BG_REG_DISPCNT] |= 0x4200;
            bg[BG_REG_WININ] = 0x3d3f;
            bg[BG_REG_WINOUT] = 0x3f;
            bg[BG_REG_WIN0V] = 0x78;
            bg[BG_REG_WIN0H] = 0xa0;
            data_02171d58.panelObjA = F_02076858(FILE_UI_OBJ_ID, 2, 0);
            data_02171d58.panelObjB = F_02076858(FILE_UI_OBJ_ID, 3, 0);
            data_0212c648 = F_02076858(FILE_UI_OBJ_ID, 4, 0);
            data_021349c0.timer = 0x1e;
            g_mode500 = 3;
        } else {
            Msg_ClearBank(5);
            FileSelect_Start(0);
        }
    }
    func_020830ec(g_0212c564());
}

// rom: 0x02079194 func_02079194 (FileSelect_PhaseMachine)
extern "C" void FileSelect_PhaseMachine(void)
{
    u8 phase = data_0212c4dc;
    switch (phase) {
    case 0:
        if (--data_021349c0.timer == 0) {
            u8 n = data_0212c7c8.count;
            u8 i;
            for (i = 0; i < n; i++) {
                if (!(data_0212c7c8.slots[data_0212c504].lo & 8))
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
            if (!(f & FILE_FLAG_INTRO_SEEN)) {
                data_021349c0.timer = 0;
                data_0212c4dc = 0;
                data_021349c0.t6 = 0;
                g_mode500 = 8;
                data_0212c7f0[idx].lo = f | FILE_FLAG_INTRO_SEEN;
                Msg_ClearBank(5);
            } else {
                Msg_ClearBank(5);
                FileSelect_Start(0);
                return;
            }
        }
        break;
    case 3:
        if (--data_021349c0.timer == 0) {
            Msg_ClearBank(5);
            FileSelect_Start(0);
            return;
        }
        break;
    }
    func_0207ad60();
    func_020830ec(g_0212c564());
}
