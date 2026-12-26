// rom: 0x0208da4c GetGlobalContext
// rom: 0x0208daec _ZN11GameContextD1Ev
// rom: 0x0208db24 _ZN11GameContext4initEv
// rom: 0x0208db60 _ZN11GameContext12loadAllFilesEv
// rom: 0x0208dc84 _ZN11GameContext7setKmsgEPvj
// rom: 0x0208dd8c _ZN11GameContext8loadFontEv
// rom: 0x0208ddcc _ZN11GameContext7getDataEj
// rom: 0x0208dde0 getDataSize
// rom: 0x0208de38 _ZN11GameContext10zelmapWordEj
// rom: 0x0208de54 _Z11Game_IsBusyv
// rom: 0x0208dea0 showMessage
// rom: 0x0208dfa4 _ZN11GameContext11getLanguageEv
// rom: 0x0208dfc0 _ZN11GameContext7getFontEv
//
// Carved unit 0x0208da4c-0x0208dfc8 plus .data 0x0211abfc-0x0211ad24 (dsd/arm9/delinks.txt), in
// ROM order, exported under the dsd/arm9/symbols.txt names. All functions use native
// C/C++ with the original regional ABI and data layout. The static GameContext owns
// its guard, destructor-registration node and singleton BSS storage. Member
// destructors retain the image's Cls_0211c6e0__dt1 / Cls_0211c138_vf00 ABIs, and
// GameContext keeps the single explicit D1 destructor entry.
#include "s3_Context.h"
#include "../region.h"
extern "C" unsigned char gRegionLanguage; // Region/language selection for KMSG columns.
extern void Heap_CreateArena(void** out, int);                                // 0x0208e05c
extern void Heap_SetMain(void** h);                                           // 0x0208e138
extern void* Main_Alloc(unsigned);                                            // 0x0208e148
extern void Main_Free(void*);                                                 // 0x0208e188
void FileTask_start(int);                                                     // 0x0208c968
extern "C" void OS_EnableIrqMask(unsigned mask);                              // 0x02016f48
extern "C" void MIi_CpuClear16(unsigned short data, void* dst, unsigned size);  // 0x02015ab0

struct WirelessBusyView {unsigned char pad[0x1c9c];int active;};
struct MessageRunContext {const void* methods;int zero,argument;};
struct ContextPaths3 {const char* values[3];};
struct ContextPaths9 {const char* values[9];};
struct ContextDestinations3 {void** values[3];};
struct FileEntry {unsigned offset,size;};
extern "C" {
extern void* contextRegionImage; // Selected regional zeldat image.
extern void* contextEntry27e; // Common zeldat entry 0x27e.
extern void* contextEntry27f; // Common zeldat entry 0x27f.
}
extern "C" {
void Cls_0211c138__ct(SubA*);              // SubA::SubA
void Cls_0211c138_vf00(SubA*);             // SubA::~SubA
void Cls_0211c6e0__ct(Thing1f8*);              // Thing1f8::Thing1f8
void Cls_0211c6e0__dt1(Thing1f8*);             // Thing1f8::~Thing1f8
void _ZN10KmsgInterpC2Ev(KmsgInterp*);
void _ZN10KmsgInterpD1Ev(KmsgInterp*);
bool _ZN10KmsgInterp3runEjiP6MsgCtx(KmsgInterp*,unsigned,int,MsgCtx*);
void func_0200c574(GameContext*,GameContext*(*)(GameContext*),void*);                 // __register_global_object
void* DataManager_loadFileToHeap(unsigned*,const char*,int);    // File_LoadAll(unsigned* outSize, const char* path, int align)
void _ZN9SoundData4initEv(...);          // SoundData::init
void func_020c4ec0(NNSG2dFont*, const void*);         // NNSG2dFont initialization
WirelessBusyView* GetWirelessSession();            // Game_GetMgr
int Game_MgrCheck(WirelessBusyView*);
extern char data_0211ed30[];             // ObjV108 vtable address point
extern char data_0211ed90[];             // ObjV80 vtable address point
extern char data_0211ed80[];             // MsgCtx vtable address point
extern const int data_020dd9ac[];        // g_langColumn: region/language -> KMSG language column
GameContext* _ZN11GameContextD1Ev(GameContext*);
void _ZN11GameContext7setKmsgEPvj(...);   // GameContext::setKmsg, called from the asm below
int _ZN11GameContext11getLanguageEv(GameContext*); // GameContext::getLanguage
void _ZN11GameContext8loadFontEv(...);     // GameContext::loadFont
void _ZN11GameContext7getDataEj(...);      // GameContext::getData
void* getDataSize(GameContext* self, unsigned* outSize, unsigned idx);
}

// ---- .data 0x0211abfc: one object, so mwcc keeps the ROM's order -----------------------------
struct S3ContextData {
    const char* fontPath;          // 0x0211abfc -> fontName
    char        pat[8];            // 0x0211ac00
#if defined(REGION_JPN)
    char zelmap[12];
    char zeldat[12];
    const char* fileName[3];
    void* fileDest[3];
    char fontName[16];
    char zeldatJp[16];
#else
    char zeldat[12]; // 0x0211ac08
    char zelmap[12]; // 0x0211ac14
    void* fileDest[3]; // 0x0211ac20 &g_patBin, &g_zeldat, &g_zelmap (bss, no dsd symbol)
    const char* fileName[3]; // 0x0211ac2c
    char zeldatJp[16]; // 0x0211ac38
    char fontName[16]; // 0x0211ac48
#endif
    char        zeldatUsSp[20];    // 0x0211ac58
    char        zeldatEuEn[20];    // 0x0211ac6c
    char        zeldatEuFr[20];    // 0x0211ac80
    char        zeldatEuGr[20];    // 0x0211ac94
    char        zeldatEuSp[20];    // 0x0211aca8
    char        zeldatEuIt[20];    // 0x0211acbc
    char        zeldatUsEn[20];    // 0x0211acd0
    char        zeldatUsFr[20];    // 0x0211ace4
    const char* zeldatRegion[9];   // 0x0211acf8 indexed by g_regionLang (0x021348d8)
    char        euKmsg[8];         // 0x0211ad1c
};
extern "C" S3ContextData data_0211abfc = {
    data_0211abfc.fontName,
#if defined(REGION_JPN)
    "pat.bin", "zelmap.bin", "zeldat.bin",
    { data_0211abfc.pat, data_0211abfc.zeldat, data_0211abfc.zelmap },
    { (void*)0x02171edc, (void*)0x02171ec8, (void*)0x02171ed4 },
    "font_jp.nftr", "zeldat_jp.bin",
#else
    "pat.bin", "zeldat.bin", "zelmap.bin",
    { (void*)REGW(0x02171e1c, 0x02171dfc, 0x02171edc), (void*)REGW(0x02171e08, 0x02171de8, 0x02171ec8), (void*)REGW(0x02171e14, 0x02171df4, 0x02171ed4) },
    { data_0211abfc.pat, data_0211abfc.zeldat, data_0211abfc.zelmap },
    "zeldat_jp.bin", "font_ltn.nftr",
#endif
    "zeldat_us_sp.bin", "zeldat_eu_en.bin", "zeldat_eu_fr.bin", "zeldat_eu_gr.bin",
    "zeldat_eu_sp.bin", "zeldat_eu_it.bin", "zeldat_us_en.bin", "zeldat_us_fr.bin",
    { data_0211abfc.zeldatJp, data_0211abfc.zeldatUsEn, data_0211abfc.zeldatUsFr, data_0211abfc.zeldatUsSp,
      data_0211abfc.zeldatEuEn, data_0211abfc.zeldatEuFr, data_0211abfc.zeldatEuGr, data_0211abfc.zeldatEuSp,
      data_0211abfc.zeldatEuIt },
#if defined(REGION_JPN)
    "jp.kmsg",
#elif defined(REGION_USA)
    "us.kmsg",
#else
    "eu.kmsg",
#endif
};

// rom: 0x0208da4c GetGlobalContext
//   extern "C" void* GetGlobalContext(void) { static GameContext ctx; return &ctx; }
extern "C" void* GetGlobalContext()
{
static GameContext context; return &context;
}

// rom: 0x0208daec _ZN11GameContextD1Ev
//   GameContext::~GameContext() {}   (members: thing, msgSmallA, msgSmallB, msgLarge, subA)
extern "C" GameContext* _ZN11GameContextD1Ev(GameContext* self)
{

    Cls_0211c6e0__dt1(&self->thing);
    _ZN10KmsgInterpD1Ev(&self->msgSmallA);
    _ZN10KmsgInterpD1Ev(&self->msgSmallB);
    _ZN10KmsgInterpD1Ev(&self->msgLarge);
    Cls_0211c138_vf00(&self->subA);
    return self;

}

// rom: 0x0208db24 _ZN11GameContext4initEv
void GameContext::init() {
    Heap_CreateArena(&heap, -1);
    Heap_SetMain(&heap);
    OS_EnableIrqMask(0x40000);
    FileTask_start(19);
    MIi_CpuClear16(0, saveBuf, 0x800);
}

// rom: 0x0208db60 _ZN11GameContext12loadAllFilesEv
//   unsigned size;
//   const char* names[3] = { "pat.bin", "zeldat.bin", "zelmap.bin" };
//   void** outs[3] = { &g_patBin, (void**)&g_zeldat, (void**)&g_zelmap };
//   for (unsigned i = 0; i < 3; i++) *outs[i] = File_LoadAll(&size, names[i], 32);
//   const char* zel[9] = { "zeldat_jp.bin", "zeldat_us_en.bin", ..., "zeldat_eu_it.bin" };
//   g_zeldatRegion = (unsigned char*)File_LoadAll(&size, zel[g_regionLang], 32);
//   g_entry27e = getData(0x27e);  g_entry27f = getData(0x27f);
//   loadFont();
//   void* kmsg = File_LoadAll(&size, "eu.kmsg", 32);
//   setKmsg(kmsg, size);
//   SoundData::init();
void GameContext::loadAllFiles()
{

    unsigned size;
    ContextPaths3 names=*(const ContextPaths3*)data_0211abfc.fileName;
    ContextDestinations3 outs=*(const ContextDestinations3*)data_0211abfc.fileDest;
    for(unsigned i=0;i<3;++i) *outs.values[i]=DataManager_loadFileToHeap(&size,names.values[i],32);
    ContextPaths9 regionNames=*(const ContextPaths9*)data_0211abfc.zeldatRegion;
    contextRegionImage=DataManager_loadFileToHeap(&size,regionNames.values[gRegionLanguage],32);
    contextEntry27e=getData(0x27e);
    contextEntry27f=getData(0x27f);
    loadFont();
    void* kmsg=DataManager_loadFileToHeap(&size,data_0211abfc.euKmsg,32);
    setKmsg(kmsg,size);
    _ZN9SoundData4initEv();

}

// rom: 0x0208dc84 _ZN11GameContext7setKmsgEPvj
void GameContext::setKmsg(void* kmsg, unsigned size) {
    if (kmsgImage) {
        msgLarge.clear();
        Main_Free(kmsgImage);
        kmsgSize = size;
        kmsgImage = kmsg;
        msgSmallA.open(kmsgImage, kmsgSize, workSmallA, 0x400);
        msgLarge.open(kmsgImage, kmsgSize, workLarge, 0x1000);
        msgSmallB.open(kmsgImage, kmsgSize, workSmallB, 0x400);
    } else {
        kmsgImage = kmsg;
        kmsgSize = size;
        workSmallA = Main_Alloc(0x400);
        msgSmallA.open(kmsgImage, kmsgSize, workSmallA, 0x400);
        workLarge = Main_Alloc(0x1000);
        msgLarge.open(kmsgImage, kmsgSize, workLarge, 0x1000);
        workSmallB = Main_Alloc(0x400);
        msgSmallB.open(kmsgImage, kmsgSize, workSmallB, 0x400);
    }
}

// rom: 0x0208dd8c _ZN11GameContext8loadFontEv
//   unsigned size;
//   void* nftr = File_LoadAll(&size, g_fontPath, 32);
//   if (!nftr) return;
//   initialize the NFTR font object
void GameContext::loadFont()
{

    unsigned size;
    void* data=DataManager_loadFileToHeap(&size,data_0211abfc.fontPath,32);
    if(!data)return;
    func_020c4ec0(&font.font,data);

}

// rom: 0x0208ddcc _ZN11GameContext7getDataEj
void* GameContext::getData(unsigned idx) {
    unsigned size;
    return ::getDataSize(this, &size, idx);
}

// rom: 0x0208dde0 getDataSize
//   GameContext::getDataSize(unsigned* outSize, unsigned idx): idx >= 0x1000 indexes the
//   {offset, size} table of zeldat_<region>.bin (g_zeldatRegion) at idx - 0x1000, else zeldat.bin
//   (g_zeldat); stores the size and returns table base + offset.
extern "C" void* getDataSize(GameContext* self,unsigned* outSize,unsigned idx)
{

    if(idx>=0x1000) {
        const char* data=(const char*)contextRegionImage;
        const char* row=data+(idx<<3);
        unsigned offset=*(const unsigned*)(row-0x8000);
        unsigned size=*(const unsigned*)(row-0x7ffc);
        void* result=(void*)(data+offset);
        *outSize=size;
        return result;
    }

    const char* data=*(const char**)REGW(0x02171e08,0x02171de8,0x02171ec8);
    const FileEntry* row=(const FileEntry*)data+idx;
    unsigned offset=*(const unsigned*)(data+(idx<<3));
    unsigned size=row->size;
    void* result=(void*)(data+offset);
    *outSize=size;
    return result;

}

// rom: 0x0208de38 _ZN11GameContext10zelmapWordEj
//   unsigned* p = g_zelmap;  return (idx & 1) ? p[idx] : p[idx] + (unsigned)p;
unsigned GameContext::zelmapWord(unsigned idx)
{

    unsigned* words=*(unsigned**)REGW(0x02171e14,0x02171df4,0x02171ed4);
    unsigned result=words[idx];
    if((idx&1)==0)result=(unsigned)((char*)words+result);
    return result;

}

// rom: 0x0208de54 _Z11Game_IsBusyv
//   BusyMgr* m = Game_GetMgr();
//   if (g_busyOverride) return true;              // 0x0212c4fc
//   if (m->active) return Game_MgrCheck(m) != 0;  // +0x1c9c
//   return false;
bool Game_IsBusy()
{

    WirelessBusyView* manager=GetWirelessSession();
    if(*(unsigned char*)REGW(0x0212c4fc,0x0212c4dc,0x0212c5bc))return true;
    if(manager->active)return Game_MgrCheck(manager)!=0;
    return false;

}

// rom: 0x0208dea0 showMessage
//   GameContext::showMessage(unsigned key, KmsgInterp* t, void* arg, int extra):
//   MsgCtx c(extra);
//   t->run(key, ((GameContext*)GetGlobalContext())->getLanguage(), &c);
//   for (int i = 0; i < t->cmdCount; i++) {
//       MsgCmd* cmd = t->cmds[i];
//       if (cmd->count()) for (int j = 0; j < cmd->count(); j++) cmd->exec(arg, j);
//       else cmd->exec(arg, 0);
//   }
extern "C" void showMessage(GameContext* self,unsigned key,KmsgInterp* interpreter,void* arg,int extra)
{

    MessageRunContext context;
    int i=0,j;
    context.methods=data_0211ed80;context.zero=i;context.argument=extra;
    GameContext* global=(GameContext*)GetGlobalContext();
    int language=_ZN11GameContext11getLanguageEv(global);
    _ZN10KmsgInterp3runEjiP6MsgCtx(interpreter,key,language,(MsgCtx*)&context);
    for(;i<interpreter->cmdCount;++i) {
        MsgCmd* command=interpreter->cmds[i];
        if(command->count()) {
            for(j=0;j<command->count();++j)command->exec(arg,j);
        }else command->exec(arg,0);
    }

}

// rom: 0x0208dfa4 _ZN11GameContext11getLanguageEv
//   return g_langColumn[g_regionLang];   (g_regionLang: 0x021348d8)
int GameContext::getLanguage() { return data_020dd9ac[gRegionLanguage]; }

// rom: 0x0208dfc0 _ZN11GameContext7getFontEv
NNSG2dFont* GameContext::getFont() { return &font.font; }
