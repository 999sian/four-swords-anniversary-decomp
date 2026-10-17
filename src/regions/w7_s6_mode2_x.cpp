// Out-of-extent mode-2 functions moved from s6_mode2.cpp.

extern "C" void Mode2_UpdateTimer(...);

extern "C" unsigned int data_02103664;

extern "C" void data_020d4470(...);

extern "C" void Mode2_TimerDigits(...);

extern "C" void Msg_ShakeHp(...);

extern "C" void F_02076858(...);

extern "C" void Mode2_ActorState7(...);

extern "C" void data_021036a8(...);

extern "C" void Pad_SetBlend(...);

extern "C" void Cls_0211c6e0_setup(...);

extern "C" void Msg_ClearCounters(...);

extern "C" void data_020ce4d0(...);

extern "C" void En_spawnKind86(...);

extern "C" void En_dirtyByte(...);

extern "C" void En_slotA(...);

extern "C" void Cls_0211c6e0_buildEnts(...);

extern "C" void g_entTick(...);

extern "C" void En_table(...);

extern "C" void Msg_Update(...);

extern "C" void MM06_SlotInit(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void WmManager_instance(...);

extern "C" void En_fxTable(...);

extern "C" void Ring_Update(...);

extern "C" void MM06_EntityTick(...);

extern "C" void Ctx_SweepActors(...);

extern "C" void a5_sound(...);

extern "C" void MM06_SetAnim(...);

extern "C" void Rand32(...);
#define EXTERN_C_DECL extern "C"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u8  g_0212C7C8[];   // 0x0212C7C8  per-stage state block
extern u32* g_0212CEB0;    // 0x0212CEB0  0x94-byte per-stage records
extern u8  g_0212C5EC[];   // 0x0212C5EC  per-slot byte table
extern u8  g_0212C5AC;     // 0x0212C5AC  "still busy" flag
extern u8  g_0212C4DC;     // 0x0212C4DC  phase counter
extern u8  g_0212C4B8;     // 0x0212C4B8
extern u8  g_mode500;      // 0x0212C500  sub-state index
extern u16 g_0212C510;     // 0x0212C510
extern u16 g_0212C514;     // 0x0212C514
extern u16 g_0212C520;     // 0x0212C520
extern u16 g_0212C540;     // 0x0212C540
extern u16 g_0212C54C;     // 0x0212C54C
extern u16 g_0212C558;     // 0x0212C558
extern u32 g_0212C550;     // 0x0212C550
extern u32 g_0212C554;     // 0x0212C554
extern u16 g_0212C584[];   // 0x0212C584  4 live counters
extern u16 g_0212C58C[];   // 0x0212C58C  4 shadow counters
extern u8  g_0212C5BC[];   // 0x0212C5BC
extern u8  g_0212C7F0[];   // 0x0212C7F0  8-byte-stride per-actor table
extern u8  g_0212C858[];   // 0x0212C858
extern u8  g_0212C820[];   // 0x0212C820
extern u8  g_0212C9A8;     // 0x0212C9A8
extern u8  g_0212C9EC[];   // 0x0212C9EC
extern u8  g_0212C618;     // 0x0212C618
extern u32 g_0212C648;     // 0x0212C648
extern u32 g_0212CED8[];   // 0x0212CED8  0x94-stride table
extern u32 g_0212C564;     // 0x0212C564  indirect call target slot
extern u8  g_02134CB0[];   // 0x02134CB0  0x20-stride per-player records
extern u8  g_021361A0[];   // 0x021361A0
extern u8  g_021036A8[];   // 0x021036A8  2 bytes per facing direction
extern u32 g_02103DA4[];   // 0x02103DA4  4-byte-stride pointer table
extern u32 g_021036C8[];   // 0x021036C8
extern u32 g_0210371C[];   // 0x0210371C
extern u32 g_021036DC[];   // 0x021036DC
extern u32 g_021036F8[];   // 0x021036F8
}

// callees
extern "C" int  func_0208fe8(void);        // 0x0208FE8
extern "C" int  func_02028fe8(void);       // 0x02028FE8
extern "C" void func_0202a60c(void);       // 0x0202A60C
extern "C" u32  func_0202a754(int a, u32 b);
extern "C" void func_0202a5f4(void);
extern "C" void func_02029a50(void* p, u32 n);
extern "C" void func_02029a44(s32 v);
extern "C" void func_02029b38(int n);
extern "C" void func_02029d0c(int a, int b);
extern "C" void func_02029fe8(int n);
extern "C" void func_0202b5d4(int a, int b);
extern "C" void func_0202b828(int a, int b, int c, int d);
extern "C" void func_020827a8(int n);
extern "C" void func_02053924(void);
extern "C" void func_02054a44(void);
extern "C" void func_02054b64(void);
extern "C" void func_0205483c(void);
extern "C" void func_02053958(void);
extern "C" void func_02053980(void);
extern "C" void func_0204a048(void);
extern "C" void func_0204a0b4(void);
extern "C" void func_0204bb9c(void);
extern "C" void func_0204bbb8(void);
extern "C" void func_0204cdd8(void);
extern "C" void func_0204e58c(void);
extern "C" void func_0204e5d4(void);
extern "C" void func_0204e70c(void);
extern "C" void func_0204e958(void);
extern "C" void func_0204bbc0(void);
extern "C" void func_0204bbb0(void);
extern "C" void func_02036250(void);
extern "C" void func_0203708(void);        // 0x020370C8? see note
extern "C" void func_02021a10(void);
extern "C" void func_02021fb0(void);
extern "C" void func_02023940(void);
extern "C" void func_02023b50(void);
extern "C" void func_020247b8(void);
extern "C" void func_02024880(void);
extern "C" void func_020264f4(void);
extern "C" void func_02026b98(void);
extern "C" void func_0202809c(void);
extern "C" void func_02027dc4(void);
extern "C" void func_0202903c(void);
extern "C" void func_020363c(void);
extern "C" void func_0203728(void);
extern "C" void func_02039650(void);
extern "C" void func_020210c8(void* p, s32 v);
extern "C" void func_0209650(void);
extern "C" int  func_02096e8(int n);
extern "C" void func_0200db54(int n);
extern "C" void* GetGlobalContext(void);   // 0x0208DA4C
extern "C" int  func_0208de54(void);        // 0x0208DE54
extern "C" int  func_02093b5c(void);        // 0x02093B5C
extern "C" int  func_02093bbc(void);
extern "C" void func_02076fe0(u32 id);
extern "C" void func_02076f40(int id);
extern "C" void func_02015af8(const void* s, void* d, u32 n);
extern "C" void func_02015ae4(void* d, const void* s, u32 n);
extern "C" void func_02015b10(void* d, u32 v, u32 n);
extern "C" void func_02080ed4(void);
extern "C" int  func_02080e0c(void);
extern "C" int  func_0208078(int n);
extern "C" int  func_02080d0(void);
extern "C" int  func_0208455c(void);
extern "C" void func_0207c334(void);
extern "C" void func_0207c26c(void);
extern "C" void func_02056f0c(void);
extern "C" void func_02054d30(void);
extern "C" void func_02054788(int n);
extern "C" void func_0206090(void);
extern "C" void func_020610c(int n);
extern "C" void func_0205f18(void);
extern "C" void func_02062fcc(void);
extern "C" void func_02072554(int n);
extern "C" void func_02076858(int a, int b, int c);
extern "C" void func_02076898(int a, int b, int c);
extern "C" void func_0208309c(void);
extern "C" void func_020830ec(void);
extern "C" void func_02083fb8(void);
extern "C" void func_02099c8(void);
extern "C" void func_0209a00(void);
extern "C" void func_0204a048b(void);
int Mode2_FaceBlocked(void);    // 0x02048DE8, src/state/m_Mode2InGame.cpp

extern "C" void func_02029650(void);      // 0x02029650
extern "C" int  func_020296e8(int n);     // 0x020296E8
extern "C" void func_02029a44(s32 v);     // 0x02029A44
extern "C" void func_02043728(void);      // 0x02043728
extern "C" void func_02054838(void);      // 0x02054838
extern "C" void func_02049a00(void);      // 0x02049A00
extern "C" u32* g_0212C648p_;             // 0x0212C648  live record pointer
extern "C" u32* g_0212CED8p_;             // 0x0212CED8  0x94-stride pointer table
extern "C" u8   g_0212C618_[];            // 0x0212C618
extern "C" u8   g_0212C4B8_;              // 0x0212C4B8
extern "C" u8   g_0212C4DC_;              // 0x0212C4DC
extern "C" u16  g_0212C520_;              // 0x0212C520
extern "C" u16  g_0212C500_[];            // 0x0212C500
extern "C" u32  g_0212C550_;              // 0x0212C550
extern "C" u32  g_0212C554_;              // 0x0212C554
extern "C" void (*g_0212C564_)();         // 0x0212C564  indirect call target
int Mode2_AllReady(void);                 // 0x02048264, src/state/m_Mode2InGame.cpp

// 0x02049654: (re)build the stage state block.  Saves two sub-tables into stack buffers,
