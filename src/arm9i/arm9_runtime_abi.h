#ifndef FOUR_SWORDS_SDK_RUNTIME_ABI_H
#define FOUR_SWORDS_SDK_RUNTIME_ABI_H

#ifdef __cplusplus
extern "C" {
#endif
unsigned int func_02016440(unsigned int data, volatile unsigned int* dest);
void R1g_CacheRange(const void* address, unsigned int length);
void func_02018c98(unsigned int value);
unsigned int R1g_DcacheClean(void);
unsigned int func_02018cd8(void);
unsigned int func_02019704(void);
unsigned int R1h_EnableIrq(unsigned int flags);
unsigned int func_02019744(unsigned int flags);
unsigned int R1g_VFlag(void);
#ifdef __cplusplus
}
#endif

#endif
