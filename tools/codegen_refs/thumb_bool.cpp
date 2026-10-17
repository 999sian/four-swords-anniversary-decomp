// rom: 0x02005470 FUN_02005470   (Thumb: return f() != 0;)  needs -thumb
// flags: -thumb
extern int Init(void);
int FUN_02005470(void) { return Init() != 0; }
