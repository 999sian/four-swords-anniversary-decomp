typedef unsigned char u8;
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

extern "C" {
extern char data_020da5ac[];
extern char data_020da5b4[];
extern char data_020da5bc[];
}

#pragma cplusplus off

// rom: 0x02067890 func_02067890
int func_02067890(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 11);
    r1 = ((int)data_020da5bc);
    r1 = (((int *)r1)[r2]);
    r0 = ((int (*)())(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x020678ac func_020678ac
int func_020678ac(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_020da5b4);
    r1 = (((int *)r1)[r2]);
    r0 = ((int (*)())(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x020678c8 func_020678c8
int func_020678c8(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_020da5ac);
    r1 = (((int *)r1)[r2]);
    r0 = ((int (*)())(r1))(r0, r1, r2);
    return r0;
}
