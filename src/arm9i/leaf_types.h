/* Minimum ABI widths inferred from the complete original ARM leaves. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef char arm9i_u32_width[(sizeof(u32) == 4) ? 1 : -1];
typedef char arm9i_u8_width[(sizeof(u8) == 1) ? 1 : -1];
typedef char arm9i_pointer_width[(sizeof(u32 *) == 4) ? 1 : -1];
