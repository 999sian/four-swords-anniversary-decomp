
extern "C" void func_020197d8(...);

extern "C" void func_020a3b74(...);

extern "C" void func_020a3ccc(...);

extern "C" void OS_CreateThread(...);
extern "C" void data_0212498c(...);

extern "C" void func_020a4634(...);
extern "C" void func_020a3f80(...);
extern "C" void func_02016f78(...);

extern "C" void func_020a3928(...);
extern "C" void func_02015d0c(...);
extern "C" void func_02016fa8(...);

extern "C" void func_020a46d4(...);
extern "C" void func_020a47e8(...);
// w3_b20a0 slice s5: 0x020a3798-0x020a4300 (NitroSDK CARD library, TWL-era layout)
#define EXTERN_C_DECL extern "C"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef volatile u32 vu32;
typedef volatile u16 vu16;
typedef int (*PFn)(void *);
typedef void (*PVFn)(void *);

#define F(T, p, o) (*(T *)((char *)(p) + (o)))

extern char cardi_common[];  // 0x0217dae0
extern char cardi_buf[];     // 0x0217da80
extern char cardi_state[];   // 0x0217e004
extern u32 cardi_list;       // 0x0217e000
extern u32 cardi_rom_base;   // 0x0217e004
extern u32 cardi_enable;     // 0x0217da64

extern "C" {
int fn_02019704();
void fn_02019718(int);
void func_02019718(int);
int func_02019704();
void func_02017a5c(void *);
void func_02019dd4();
int fn_020197d8();
void fn_02019dd4();
void fn_02019e70(void *);
void fn_02019420(void *);
void fn_02019e94(void *, int, int, int);
void OS_InitEvent(void *);
void func_02019420(void *);
void func_02019e94(void *, int, int, int);
int func_020a37f0(void *);
int fn_02017364(u32);
void fn_02019f3c(void *, int);
void fn_02019434(void *, int, int, void *, void *);
void fn_02015d0c(void *, void *, u32);
void fn_02015b10(int, void *, u32);
void fn_02017860(void *, void *, void *, void *, u32, u32);
void fn_02017b14(void *);
void fn_02017a5c(void *);
void fn_02017aac(void *);
void fn_02017c38(void *, int);
void func_02017c38(void *, int);
void func_020a3d90(void *);
void fn_020184b8(void *, u32);
void fn_0201a16c(int, void *);
int fn_02019044();
void fn_02017ce8(int);
void fn_02016f78(u32);
void fn_02016fa8(u32);
void fn_020a4634();
void fn_020a46d4();
void fn_020a47e8();
void fn_020a3b74();
void fn_020a3d90(void *);
void fn_020a3ccc();
void fn_020a3f80(u32);
void fn_020a3928(int);
void *fn_020a3950();
int fn_020a37f0(void *);
int OS_WakeupThreadDirect(void *);
}
void func_020a3798(void *);
void func_020a39e8(u32, u32);
void func_020a3b9c();
void func_020a3e8c(int, u32, int);
void func_020a3ec0(u32, u32);
int func_020a3f40();
u32 func_020a3fc8();
void func_020a40f8();






