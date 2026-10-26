#pragma once
#include "name5_update_state.h"
static inline void Name5_Select(int direction, const Name5BgState* bg)
{
        switch (CTX_SEL()) {
        case 0:
            switch (direction) {
            case 0:
                if (FLAGS0 & 0x1000) CTX_SEL() = 5;
                else if (bg->flag) CTX_SEL() = 6;
                else CTX_SEL() = 1;
                break;
            case 6: case 7: CTX_SEL() = 1; break;
            }
            break;
        case 1:
            switch (direction) {
            case 0: CTX_SEL() = 3; break;
            case 6:
                if (FLAGS0 & 0x400) CTX_SEL() = 4;
                else CTX_SEL() = 2;
                break;
            case 1:
                if (FLAGS0 & 0x1000) CTX_SEL() = 5;
                else if (bg->flag) CTX_SEL() = 6;
                break;
            case 2:
                if (FLAGS0 & 0x1000) CTX_SEL() = 5;
                else CTX_SEL() = 0;
                break;
            case 3: case 4: CTX_SEL() = 0; break;
            }
            break;
        case 2:
            switch (direction) {
            case 0: CTX_SEL() = 3; break;
            case 1: case 2:
                if (FLAGS0 & 0x400) CTX_SEL() = 4;
                else CTX_SEL() = 1;
                break;
            }
            break;
        case 3:
            switch (direction) {
            case 2:
                if (bg->flag) CTX_SEL() = 6;
                else if (FLAGS0 & 0x400) CTX_SEL() = 4;
                else CTX_SEL() = 1;
                break;
            case 3:
                if (FLAGS0 & 0x400) CTX_SEL() = 4;
                else CTX_SEL() = 1;
                break;
            case 4: case 5: case 6: CTX_SEL() = 2; break;
            }
            break;
        case 4:
            switch (direction) {
            case 0: CTX_SEL() = 3; break;
            case 1: if (bg->flag) CTX_SEL() = 6; break;
            case 2: case 3: case 4: CTX_SEL() = 1; break;
            case 6: CTX_SEL() = 2; break;
            }
            break;
        case 5:
            switch (direction) {
            case 0: if (bg->flag) CTX_SEL() = 6; else CTX_SEL() = 3; break;
            case 4: CTX_SEL() = 0; break;
            case 6: CTX_SEL() = 1; break;
            }
            break;
        case 6:
            switch (direction) {
            case 4:
                if (FLAGS0 & 0x1000) CTX_SEL() = 5;
                else CTX_SEL() = 0;
                break;
            case 5: CTX_SEL() = 1; break;
            case 6: CTX_SEL() = 3; break;
            }
            break;
        }
}
