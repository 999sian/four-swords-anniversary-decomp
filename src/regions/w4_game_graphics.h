#ifndef W4_GAME_GRAPHICS_H
#define W4_GAME_GRAPHICS_H

typedef unsigned short u16;
typedef unsigned int u32;

struct GraphicsScanlineState {
    int prefix[0x534 / 4];
    int offsets[256];
};
extern GraphicsScanlineState* g_0217d348;
extern int g_0217d178;
extern int g_0217d17c;
extern int g_0217d180;
extern int g_0217d184;

extern "C" {
void func_0209a8b8(void);
void SubTask_InitBgSub0(int enabled);
u32 func_0209aeb8(u32 code);
u32 func_0209af98(u32 code);
void func_0209b2f4(u16* map, int x, int y, int width, int height, int palette, u16 tile);
void Gfx_MapB(u16* map, int x, int y, u16 palette, u16 tile);
void func_02012de8(u32 enabled);
void func_02016de0(u32 mask, void (*callback)(void));
u32 func_02016f48(u32 mask);
u32 func_02016f78(u32 mask);
}
void Gx_FifoOn(void);

#endif
