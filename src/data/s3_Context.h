#pragma once
// GameContext: the big singleton at 0x021763ec (accessor GetGlobalContext 0x0208da4c).
// Owns the main heap handle, the loaded data files (pat/zeldat/zelmap/font/kmsg) and three KMSG interpreters.
#include "s3_Kmsg.h"
#include "../regions/a5_text_surfaces.h"

struct SubA        { char d[0x1c];  SubA();  ~SubA(); };          // 0x209a63c / 0x209a65c   (vptr 0x0211c140)
struct FontHolder { NNSG2dFont font; char unknown08[8]; };
struct Thing1f8    { char d[0x2b8]; Thing1f8(); ~Thing1f8(); };   // 0x209df50 / 0x209e004

struct GameContext {
    void*        heap;           // +00 NNSFndHeapHandle; g_mainHeap points here
    SubA         subA;           // +04
    FontHolder   font;           // +20
    void*        kmsgImage;      // +30 eu.kmsg file image (0 until loaded)
    void*        workSmallA;     // +34 0x400 work pool for msgSmallA
    void*        workLarge;      // +38 0x1000 work pool for msgLarge
    void*        workSmallB;     // +3C 0x400 work pool for msgSmallB
    unsigned     kmsgSize;       // +40
    KmsgInterp   msgLarge;       // +44
    ObjV80       v80;            // +80
    ObjV108      v108;           // +108
    ObjV108      v144;           // +144
    KmsgInterp   msgSmallB;      // +180
    KmsgInterp   msgSmallA;      // +1BC
    Thing1f8     thing;          // +1F8
    char         saveBuf[0x800]; // +4B0 (0x2b8 past +1F8; save-image work area, see docs/SAVE_FORMAT.md)

    GameContext() { kmsgImage = 0; }
    void  init();                              // 0x0208db24
    void  loadAllFiles();                      // 0x0208db60
    void  setKmsg(void* kmsg, unsigned size);  // 0x0208dc84
    void  loadFont();                          // 0x0208dd8c
    void* getData(unsigned idx);               // 0x0208ddcc
    void* getDataSize(unsigned* outSize, unsigned idx);   // 0x0208dde0
    unsigned zelmapWord(unsigned idx);         // 0x0208de38
    void  showMessage(unsigned key, KmsgInterp* t, void* arg, int extra);   // 0x0208dea0
    int   getLanguage();                       // 0x0208dfa4
    NNSG2dFont* getFont();                     // 0x0208dfc0
    ~GameContext();                            // 0x0208daec
};
typedef char context_path_offset[((unsigned int)&(((GameContext*)0)->v80) == 0x80) ? 1 : -1];
typedef char context_v108_offset[((unsigned int)&(((GameContext*)0)->v108) == 0x108) ? 1 : -1];
typedef char context_v144_offset[((unsigned int)&(((GameContext*)0)->v144) == 0x144) ? 1 : -1];
typedef char context_msg_b_offset[((unsigned int)&(((GameContext*)0)->msgSmallB) == 0x180) ? 1 : -1];
extern "C" void* GetGlobalContext(void);       // 0x0208da4c
bool Game_IsBusy();                            // 0x0208de54
