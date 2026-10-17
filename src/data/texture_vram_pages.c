/* GX_BeginLoadTexPltt uses palettePages[bankMask >> 4] as a base <<12.
 * GX_BeginLoadTex uses texturePages[bankMask] and shifts each field <<12.
 * GX_LoadTex splits a transfer at firstRunPages when secondBasePage is nonzero.
 * These are compressed physical addresses/spans in 4096-byte pages, not pointers.
 * The indexed texture mask uses A/B/C/D bits 0..3; palette uses E/F/G bits 4..6. */
enum VramPage {
    VRAM_NO_PAGE = 0,
    VRAM_A_PAGE = 0x06800000 >> 12,
    VRAM_B_PAGE = 0x06820000 >> 12,
    VRAM_C_PAGE = 0x06840000 >> 12,
    VRAM_D_PAGE = 0x06860000 >> 12,
    VRAM_E_PAGE = 0x06880000 >> 12,
    VRAM_F_PAGE = 0x06890000 >> 12,
    VRAM_G_PAGE = 0x06894000 >> 12,
    VRAM_128K_PAGES = 0x20000 >> 12,
    VRAM_256K_PAGES = 0x40000 >> 12
};
typedef struct TextureBankPages {
    unsigned short firstBasePage;
    unsigned short secondBasePage;
    unsigned short firstRunPages;
} TextureBankPages;
typedef struct TextureVramTransferTables {
    unsigned short palettePages[8];
    TextureBankPages texturePages[16];
} TextureVramTransferTables;
#define gTextureVramTransferTables data_020cd1fc
/* semantic-data: palette bank bases and texture bank-run transfer descriptors.
 * Preserve interior aliases data_020cd20c/+16, data_020cd20e/+18,
 * data_020cd210/+20; their fields are not independent objects. */
TextureVramTransferTables gTextureVramTransferTables = {
    { VRAM_NO_PAGE, VRAM_E_PAGE, VRAM_F_PAGE, VRAM_E_PAGE,
      VRAM_G_PAGE, VRAM_NO_PAGE, VRAM_F_PAGE, VRAM_E_PAGE },
    {
        {VRAM_NO_PAGE, VRAM_NO_PAGE, 0},              /* none */
        {VRAM_A_PAGE, VRAM_NO_PAGE, 0},               /* A */
        {VRAM_B_PAGE, VRAM_NO_PAGE, 0},               /* B */
        {VRAM_A_PAGE, VRAM_NO_PAGE, 0},               /* AB */
        {VRAM_C_PAGE, VRAM_NO_PAGE, 0},               /* C */
        {VRAM_A_PAGE, VRAM_C_PAGE, VRAM_128K_PAGES},  /* AC */
        {VRAM_B_PAGE, VRAM_NO_PAGE, 0},               /* BC */
        {VRAM_A_PAGE, VRAM_NO_PAGE, 0},               /* ABC */
        {VRAM_D_PAGE, VRAM_NO_PAGE, 0},               /* D */
        {VRAM_A_PAGE, VRAM_D_PAGE, VRAM_128K_PAGES},  /* AD */
        {VRAM_B_PAGE, VRAM_D_PAGE, VRAM_128K_PAGES},  /* BD */
        {VRAM_A_PAGE, VRAM_D_PAGE, VRAM_256K_PAGES},  /* ABD */
        {VRAM_C_PAGE, VRAM_NO_PAGE, 0},               /* CD */
        {VRAM_A_PAGE, VRAM_C_PAGE, VRAM_128K_PAGES},  /* ACD */
        {VRAM_B_PAGE, VRAM_NO_PAGE, 0},               /* BCD */
        {VRAM_A_PAGE, VRAM_NO_PAGE, 0}                /* ABCD */
    }
};
