#pragma once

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
extern "C" void NNSi_G2dInitPlttRefs(...);
extern "C" void NNSi_G2dInitPlttRefs2(...);
static inline void SceneCanvas_InitPltt(SceneCanvasRef* c)
{
    NNSi_G2dInitPlttRefs((void*)(0x28 + (unsigned int)c));
    NNSi_G2dInitPlttRefs2((void*)(0x4c + (unsigned int)c));
}
#define g_0217a258 g_0217a258_untyped
