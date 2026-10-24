#pragma once

struct SceneSubBgState {
    unsigned char pad00[0xfc];
    int fade0, fade1, fade2, fade3;
};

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
struct SceneChildVtables {
    void* primary;
    unsigned char pad04[0x2c];
    void* secondary;
    SceneChildVtables();
    SceneChildVtables(void* primaryTable, void* secondaryTable)
        : primary(primaryTable), secondary(secondaryTable) {}
    static void* operator new(unsigned long, void* place) { return place; }
};
extern "C" unsigned char data_02124b88[], data_02124bb0[];
static inline void SceneInitChildVtables(SceneChildVtables* child)
{
    child->primary = (void*)data_02124b88;
    child->secondary = (void*)data_02124bb0;
}
static inline void SceneInitChildVtables(void* primary, void* secondary, SceneChildVtables* child)
{
    child->primary = primary;
    child->secondary = secondary;
}
inline SceneChildVtables::SceneChildVtables()
{
    primary = (void*)data_02124b88;
    secondary = (void*)data_02124bb0;
}
