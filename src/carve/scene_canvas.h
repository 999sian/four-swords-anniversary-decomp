#pragma once

struct SceneBgControl {
    unsigned short priority : 2;
    unsigned short settings : 14;
};

struct SceneSubBgState {
    unsigned char pad00[0xfc];
    int fade0, fade1, fade2, fade3;
};

static inline SceneSubBgState* SceneFinishSubBg(SceneSubBgState* tail, int fade, unsigned int control, volatile unsigned short* bg)
{
    *bg = (control & ~3u) | 3u;
    tail->fade0 = 4;
    tail->fade1 = fade;
    tail->fade2 = 10;
    tail->fade3 = 6;
    return tail;
}

static inline SceneSubBgState* SceneFinishSubBgReg(SceneSubBgState* tail, int fade, volatile unsigned short* bg)
{
    *bg = (*bg & ~3u) | 3u;
    tail->fade0 = 4;
    tail->fade1 = fade;
    tail->fade2 = 10;
    tail->fade3 = 6;
    return tail;
}

enum SceneBgPriorityControl { SceneBgPriorityControlNone = 0, SceneBgPriorityControlMask = 0xffff };
static inline SceneSubBgState* SceneFinishSubBgControl(SceneSubBgState* tail, int fade, SceneBgPriorityControl control, volatile unsigned short* bg)
{
    *bg = ((unsigned int)control & ~3u) | 3u;
    tail->fade0 = 4;
    tail->fade1 = fade;
    tail->fade2 = 10;
    tail->fade3 = 6;
    return tail;
}

struct SceneCanvasRef {
    unsigned char pad00[0x1c];
    void* cellData;
    unsigned char pad20[4];
    void* animBank;
    unsigned char plttRefs[0x24];
    unsigned char plttRefs2[0x24];
};
// The initializer undefines this staging name after the old byte-array declaration.
extern "C" SceneCanvasRef g_0217a258;
static inline SceneCanvasRef* SceneCanvas(void) { return &g_0217a258; }
#define g_0217a258 g_0217a258_untyped
extern "C" unsigned char data_02124b88[], data_02124bb0[];
struct SceneChildVtables {
    void* primary;
    unsigned char pad04[0x2c];
    void* secondary;
};
static inline void SceneInitChildVtables(SceneChildVtables* child)
{
    child->primary = (void*)data_02124b88;
    child->secondary = (void*)data_02124bb0;
}
static inline void SceneSetChildVtables(SceneChildVtables* child, void* primary, void* secondary)
{
    child->primary = primary;
    child->secondary = secondary;
}