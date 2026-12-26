#ifndef C5_SCREEN3_FADE_H
#define C5_SCREEN3_FADE_H

// Volatile view of g_s3Fade (0x0217D188) for Screen3_Enter's ordered fade/tail reset.
namespace s3v { extern "C" volatile unsigned int g_s3Fade; }

#endif
