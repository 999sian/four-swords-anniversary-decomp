/* Recovered algorithms using the observed object field offsets. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
#define F16(p,o) (*(u16*)((u8*)(p)+(o)))
#define F32(p,o) (*(u32*)((u8*)(p)+(o)))
#define S32(p,o) (*(s32*)((u8*)(p)+(o)))
#define FPTR(p,o) (*(u8**)((u8*)(p)+(o)))
#define REG16(a) (*(volatile u16*)(a))
#define SHARED_PTR (*(u8**)0x0380fff4)

#if ARM7I_FUNCTION == 0x02fa3e98
/* Original-byte evidence selects the compiler level below. */
#pragma optimization_level 3
/* RC4 with caller-selected initial keystream discard. */
void ARM7I_02FA3E98(const u8* key, u32 keyLength, u32 discard, u8* data, u32 size)
{
    u8 state[256];
    u32 i, j, k;
    u8* position;
    u8 tmp;
    for (i = 0; i < 256; i++)
        state[i] = i;
    j = 0;
    k = 0;
    for (i = 0; i < 256; i++) {
        j = (j + state[i] + key[k]) & 255;
        k++;
        if (k >= keyLength)
            k = 0;
        tmp = state[i];
        state[i] = state[j];
        state[j] = tmp;
    }
    j = 0;
    i = 0;
    for (k = 0; k < discard; k++) {
        i = (i + 1) & 255;
        j = (j + state[i]) & 255;
        tmp = state[i];
        state[i] = state[j];
        state[j] = tmp;
    }
    position = data;
    for (k = 0; k < size; k++) {
        i = (i + 1) & 255;
        j = (j + state[i]) & 255;
        tmp = state[i];
        state[i] = state[j];
        state[j] = tmp;
        *position++ ^= state[(state[i] + state[j]) & 255];
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa6af0
/* Order discovered networks by availability, priority, nearby-time signal, and age. */
int ARM7I_02FA6AF0(const void* left, const void* right)
{
    const u8* a = left;
    const u8* b = right;
    s32 difference;
    if ((F32(b, 0x54) != 0 || F32(b, 0x80) != 0) &&
        (F32(a, 0x54) == 0 && F32(a, 0x80) == 0))
        return 1;
    if ((F32(b, 0x54) == 0 && F32(b, 0x80) == 0) &&
        (F32(a, 0x54) != 0 || F32(a, 0x80) != 0))
        return -1;
    if (!(F16(a, 0x88) & 0x10) && (F16(b, 0x88) & 0x10))
        return 1;
    if ((F16(a, 0x88) & 0x10) && !(F16(b, 0x88) & 0x10))
        return -1;
    if (S32(a, 0x98) != S32(b, 0x98)) {
        difference = S32(a, 0x94);
        difference = S32(b, 0x94) - difference;
        if ((difference < 0 ? -difference : difference) < 5)
            return S32(b, 0x98) - S32(a, 0x98);
    }
    if (S32(b, 0x94) == S32(a, 0x94))
        return S32(b, 0x8c) - S32(a, 0x8c);
    return S32(b, 0x94) - S32(a, 0x94);
}
#endif

