#pragma once
// What the setup of the map screen (main mode 5, Mm5_ScreenBringUp in a_icon.cpp) writes.

// One background's registers, copied to the hardware once a frame
struct MapBgRegs {
    volatile unsigned short control;        // BGxCNT
    volatile unsigned short scrollX;
    volatile unsigned short scrollY;
    unsigned short          pad06;
    unsigned int            tilemap;
};
struct MapDisplayRegs {                     // g_0212c75c
    volatile unsigned short control;        // +0x00  DISPCNT, low half
    unsigned short          pad02[3];
    MapBgRegs               bg[4];          // +0x08
    unsigned char           pad38[0x2e];
    volatile unsigned short blendControl;   // +0x66  BLDCNT
    volatile unsigned short blendAlpha;     // +0x68  BLDALPHA
};
struct MapCamera {                          // g_0212c648
    void*                   target;         // +0x00  the object it follows
    unsigned char           pad04[0x1c];
    volatile short          x;              // +0x20
    volatile short          y;              // +0x22
};
struct MapScreenWork {                      // data_021349c0
    unsigned char           pad00[4];
    volatile unsigned short timer;          // +0x04
    unsigned short          step;           // +0x06
    unsigned char           pad08[2];
    unsigned char           bestKey;        // +0x0a  the best key all players have for all stages, 0 = none
    unsigned char           lastArea;       // +0x0b  a key adds area 6
    unsigned char           pad0c[0x14];
    volatile unsigned int   inputDelay;     // +0x20  frames until the cursor can move
    unsigned char           pad24[2];
    unsigned short          bg1OffsetX;     // +0x26  BG1 is shifted by this against the others
};
struct MapWidgets {                         // data_02171d58
    volatile unsigned char  unk00;
    unsigned char           unk01;
    unsigned char           unk02;
    unsigned char           pad03[5];
    unsigned int            unk08;
    unsigned int            unk0c;
    int                     unk10;
    void*                   cursor;         // +0x14  the object that shows the selected area
    unsigned int            unk18;
    unsigned int            unk1c;
};
typedef char MapDisplayRegs_blend_check[((unsigned int)&((MapDisplayRegs*)0)->blendControl == 0x66) ? 1 : -1];
typedef char MapScreenWork_offset_check[((unsigned int)&((MapScreenWork*)0)->bg1OffsetX == 0x26) ? 1 : -1];
typedef char MapWidgets_1c_check[((unsigned int)&((MapWidgets*)0)->unk1c == 0x1c) ? 1 : -1];

enum { MAP_BACKDROP_COLOR = 0x6739 };
enum { MAP_CAMERA_START = -8, MAP_SCROLL_START = 0xfff8 };      // the same position
enum { MAP_FIRST_TIMER = 0x6a, MAP_INPUT_DELAY = 8 };
enum { MAP_LAST_AREA = 5, MAP_LAST_AREA_WITH_KEY = 6 };

enum {
    MAP_DISPCNT = 0x1d40,           // BG0, BG2, BG3 and the sprites; 1D sprite tiles
    MAP_BG0_CONTROL = 0x0010,       // priority 0, tiles 4, map 0
    MAP_BG1_CONTROL = 0x0209,       // priority 1, tiles 2, map 2
    MAP_BG2_CONTROL = 0x040a,       // priority 2, tiles 2, map 4
    MAP_BG3_CONTROL = 0x060b,       // priority 3, tiles 2, map 6
    MAP_BLEND_CONTROL = 0x3fbf,     // every layer, brightening
    MAP_BLEND_ALPHA = 0x070c        // 12/16 of the first target, 7/16 of the second
};

enum { OBJECT_MAP = 0x46 };         // everything drawn on the map, its variant says what
enum { TRANSITION_OPEN = 1 };

// a5_sound's commands and sounds
enum { SOUND_STOP_ALL = 0x80010000, SOUND_MAP = 0x58 };

// The message box's colours: 1-5, 14 and 15 of BG palette 1
#define MESSAGE_PALETTE(color)      (16 + (color))

#define gScreenFade                 g_0212C5AC      // not 0 while a palette fade is running
#define gMapDisplay                 ((MapDisplayRegs*)&g_0212C75C)
#define gMapCamera                  ((MapCamera*)&g_0212C648)
#define gMapScreen                  ((MapScreenWork*)data_021349c0)
#define gMapWidgets                 ((MapWidgets*)&data_02171d58)
#define gMapState                   g_mode500
#define gUpdateObjects              g_0212C564_v
#define gSoundDisabled              data_0212c4f8   // a5_sound does nothing while it's set

// Mm5_PhaseStep's steps, and what it sets up
#define gMapStep                    g_0212C4DC
enum { MAP_STEP_SETUP, MAP_STEP_SYNC, MAP_STEP_SHARE_PROGRESS };
enum {
    MAP_PALETTES = 0xf,
    MAP_GRAPHICS = 0x14,
    MAP_SUB_MODE = 5,               // what the sub screen shows meanwhile
    MAP_SHARE_FRAMES = 8            // frames the players' progress is exchanged for
};
#define gLocalPlayer                g_0212C504
#define gPlayerProgress             data_0212c7f0           // by player, FileFlag bits; data_0212c7c8.file too
#define GLOBAL_CONTEXT_SELECTED_AREA 0xcb0                  // offset of the byte

// Link mode 4: the consoles wait for each other. 5: they exchange their keys every frame.
enum { LINK_MODE_SYNC = 4, LINK_MODE_KEYS = 5 };
// A word of the packets (LinkPacket in link_state.h) for PROGRESS_SHARED: the one this console sends, and the
// ones that came in.
#define gLinkSendProgress           (*(u32*)(g_0212c9a8 + 0x3c))
#define LINK_RECEIVED_PROGRESS(player) (*(u32*)(g_0212c9a8 + (player) * 0x34 + 0xa4))
enum { PROGRESS_SHARED = 0x1000 };  // the progress bit every console gets to know of each player

// The helpers with placeholder or misleading names
#define Map_LoadPicture             func_02078A90   // (area): with the areas that are open
#define Palettes_LoadSet            func_02029b38
#define Graphics_LoadSet            func_02029fe8
#define EntPool_ClearMemory         func_0204bb9c
#define EntPool_InitLists           func_0204bbb8
#define MessageBoxes_Clear          func_0204a048
#define SubMode_Set                 func_020827a8   // (subMode)
#define Link_StartMode              Msg_ClearBank   // (mode)
#define Link_IsModeDone             ((int (*)(void))func_020280d0)
#define Keys_FrameReady             ((int (*)(void))func_02028fe8)  // in a wireless game: every console's keys are here
#define Display_Reset               func_0202a60c
#define BgPalette_SetColor          func_02029d0c   // (index, color)
#define Transition_Start            Actor_SpawnSlot58   // (object it centres on or null, type)
#define Object_Spawn                F_02076858      // (type, variant, param)
#define Players_GetBestKey          Mode2_FaceCount
#define Sound_ResetBgm              func_02076f40
