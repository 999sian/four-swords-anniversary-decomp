/* Original func_02029a68 mode 2 publishes this table. Guarded palette
 * consumers extract three unsigned5-bit channels and load32 halfwords per
 * bank at offsets0/+0x40/+0x80, then OR the contributions. Every stored
 * red value occupies only0x001f, green only0x03e0, blue only0x7c00.
 * Runtime activation of this mode is not established by the review. */
struct Rgb555ChannelContributions {
    unsigned short red[32];
    unsigned short green[32];
    unsigned short blue[32];
};
struct Rgb555ChannelContributions data_020cfb7c = {
    {0,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,30,31,31,31},
    {0,128,160,192,224,256,288,320,352,384,416,448,480,512,544,576,608,640,672,704,736,768,800,832,864,896,928,960,960,992,992,992},
    {0,4096,5120,6144,7168,8192,9216,10240,11264,12288,13312,14336,15360,16384,17408,18432,19456,20480,21504,22528,23552,24576,25600,26624,27648,28672,29696,30720,30720,31744,31744,31744}
};
