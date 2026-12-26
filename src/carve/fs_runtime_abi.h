#ifndef FOUR_SWORDS_FS_RUNTIME_ABI_H
#define FOUR_SWORDS_FS_RUNTIME_ABI_H

#ifdef __cplusplus
extern "C" {
#endif
typedef struct FSiCommand FSiCommand;
int func_0200f69c(struct FSiCommand* command, unsigned int id, int sync);
int FS_SeekFile(void* file, int offset, int origin);
int func_02012508(unsigned char* file, int offset, int origin);
int FSi_RomArchive_ReadFile(void* archive, void* file, void* dest, unsigned int* length);
int FSi_RomArchive_WriteFile(void* archive, void* file, void* dest, unsigned int* length);
int FSi_RomArchive_OpenFileFast(void* archive, void* file, unsigned int id, unsigned int mode);
typedef int (*FSiRomReadWriteProc)(void*, void*, void*, unsigned int*);
typedef int (*FSiRomOpenFastProc)(void*, void*, unsigned int, unsigned int);
#ifdef __cplusplus
}
#endif

#endif
