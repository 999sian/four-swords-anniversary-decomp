// Slice fsoam - NARC/FS image loader, G2D anim controller, OAM manager, load cores.
#include "w3_b20c0_fsoam.h"

// rom: 0x020c29c8 parse_NARC_FNT_FAT_FIMG
FX int parse_NARC_FNT_FAT_FIMG(NarcArchive* archive, const char* path, u8* narc)
{
    u8* fat = 0;
    u8* fnt = 0;
    u8* img = 0;
    s32 i;
    u8* p;
    s32 n;

    if (!parse_NARC(narc)) {
        return 0;
    }
    p = narc + *(u16*)(narc + 12);
    n = *(u16*)(narc + 14);
    for (i = 0; i < n; i++) {
        switch (*(u32*)p) {
        case 0x46415442: fat = p; break;
        case 0x46494d47: img = p; break;
        case 0x464e5442: fnt = p; break;
        }
        p += *(u32*)(p + 4);
    }
    func_0200fce4(&archive->archive);
    u8* image = img + 8;
    archive->narc = narc;
    archive->fat = fat;
    archive->img = image;
    if (!func_0200fd08(&archive->archive, path, strlen(path))) {
        return 0;
    }
    if (func_02012410(&archive->archive, image, (u32)(fat + 12 - image), *(u32*)(fat + 4) - 12,
                      (u32)(fnt + 8 - image), *(u32*)(fnt + 4) - 8, 0, 0)) {
        return 1;
    }
    func_0200fe08(&archive->archive);
    return 0;
}

// rom: 0x020c2b38 FS_ImageFromPath
FX u8* FS_ImageFromPath(const char* path)
{
    FsFile f;
    u8* r = 0;
    FSi_InitCommandFile(&f);
    if (FS_OpenFile(&f, path)) {
        NarcArchive* archive = (NarcArchive*)f.arc;
        r = archive->img + func_02012780(&f);
        FS_CloseFile(&f);
    }
    return r;
}
