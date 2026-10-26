#pragma once
#include "name5_update_state.h"
static inline void Name5_Select(int direction, const Name5BgState* bg, const u32* fileRecords)
{
        switch ((((u8*)GetGlobalContext())[0xCB0])) {
        case 0:
            switch (direction) {
            case 0:
                if (fileRecords[10] & 0x1000) (((u8*)GetGlobalContext())[0xCB0]) = 5;
                else if (bg->flag) (((u8*)GetGlobalContext())[0xCB0]) = 6;
                else (((u8*)GetGlobalContext())[0xCB0]) = 1;
                break;
            case 6: case 7: (((u8*)GetGlobalContext())[0xCB0]) = 1; break;
            }
            break;
        case 1:
            switch (direction) {
            case 0: (((u8*)GetGlobalContext())[0xCB0]) = 3; break;
            case 6:
                if (fileRecords[10] & 0x400) (((u8*)GetGlobalContext())[0xCB0]) = 4;
                else (((u8*)GetGlobalContext())[0xCB0]) = 2;
                break;
            case 1:
                if (fileRecords[10] & 0x1000) (((u8*)GetGlobalContext())[0xCB0]) = 5;
                else if (bg->flag) (((u8*)GetGlobalContext())[0xCB0]) = 6;
                break;
            case 2:
                if (fileRecords[10] & 0x1000) (((u8*)GetGlobalContext())[0xCB0]) = 5;
                else (((u8*)GetGlobalContext())[0xCB0]) = 0;
                break;
            case 3: case 4: (((u8*)GetGlobalContext())[0xCB0]) = 0; break;
            }
            break;
        case 2:
            switch (direction) {
            case 0: (((u8*)GetGlobalContext())[0xCB0]) = 3; break;
            case 1: case 2:
                if (fileRecords[10] & 0x400) (((u8*)GetGlobalContext())[0xCB0]) = 4;
                else (((u8*)GetGlobalContext())[0xCB0]) = 1;
                break;
            }
            break;
        case 3:
            switch (direction) {
            case 2:
                if (bg->flag) (((u8*)GetGlobalContext())[0xCB0]) = 6;
                else if (fileRecords[10] & 0x400) (((u8*)GetGlobalContext())[0xCB0]) = 4;
                else (((u8*)GetGlobalContext())[0xCB0]) = 1;
                break;
            case 3:
                if (fileRecords[10] & 0x400) (((u8*)GetGlobalContext())[0xCB0]) = 4;
                else (((u8*)GetGlobalContext())[0xCB0]) = 1;
                break;
            case 4: case 5: case 6: (((u8*)GetGlobalContext())[0xCB0]) = 2; break;
            }
            break;
        case 4:
            switch (direction) {
            case 0: (((u8*)GetGlobalContext())[0xCB0]) = 3; break;
            case 1: if (bg->flag) (((u8*)GetGlobalContext())[0xCB0]) = 6; break;
            case 2: case 3: case 4: (((u8*)GetGlobalContext())[0xCB0]) = 1; break;
            case 6: (((u8*)GetGlobalContext())[0xCB0]) = 2; break;
            }
            break;
        case 5:
            switch (direction) {
            case 0: if (bg->flag) (((u8*)GetGlobalContext())[0xCB0]) = 6; else (((u8*)GetGlobalContext())[0xCB0]) = 3; break;
            case 4: (((u8*)GetGlobalContext())[0xCB0]) = 0; break;
            case 6: (((u8*)GetGlobalContext())[0xCB0]) = 1; break;
            }
            break;
        case 6:
            switch (direction) {
            case 4:
                if (fileRecords[10] & 0x1000) (((u8*)GetGlobalContext())[0xCB0]) = 5;
                else (((u8*)GetGlobalContext())[0xCB0]) = 0;
                break;
            case 5: (((u8*)GetGlobalContext())[0xCB0]) = 1; break;
            case 6: (((u8*)GetGlobalContext())[0xCB0]) = 3; break;
            }
            break;
        }
}
