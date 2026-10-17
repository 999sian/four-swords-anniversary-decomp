#ifndef FONT_DECODERS_H
#define FONT_DECODERS_H

typedef unsigned int (*SDKFontDecoder)(const void** cursor);
extern "C" {
unsigned int func_020c6f40(const void** cursor);
unsigned int func_020c6f2c(const void** cursor);
unsigned int func_020c6fb0(const void* volatile* cursor);
unsigned int func_020c7004(const void** cursor);
extern SDKFontDecoder data_020df104[4];
}

#endif
