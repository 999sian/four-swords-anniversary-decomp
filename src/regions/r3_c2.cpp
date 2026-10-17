typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#pragma arm on

extern const u32 tbl_021351a0[];

extern u8 g_0212c4c8;
extern u32 g_0212c56c;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#pragma arm on

extern void sub_02016528(u32, u32);


extern u8 tbl_021351c0[];
#define END_021351c0 0x0213524cu


extern u32 sub_020909c8(void);
extern u32 sub_02090ea4(void);
extern void sub_0208da4c(void);
extern u32 sub_0208de54(void);
extern void sub_020921bc(u32);
extern u32 sub_020ae318(u32, u8 *);
extern u8 g_0212ca20[];

u32 f_02082f3c(void) {
    u32 a = sub_020909c8();
    u32 b = sub_02090ea4();
    sub_0208da4c();
    if (sub_0208de54() != 0) {
        if (b == 8 || b == 11) {
            sub_020921bc(a);
            return sub_020ae318(a, g_0212ca20 + 48);
        }
    }
    return 0xff;
}
