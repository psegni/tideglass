#include "tideglass/tg.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

int tg_filter_eval(const uint8_t *program, size_t len, const tg_sample *sample) {
    double stack[16];
    int sp = 0;
    for (size_t pc = 0; pc < len; ++pc) {
        uint8_t op = program[pc];
        switch (op & 0xf0u) {
            case 0x00: stack[sp++] = (double)(op & 0x0fu); break;
            case 0x10: stack[sp++] = sample ? sample->water_level : 0.0; break;
            case 0x20: stack[sp++] = sample ? sample->salinity : 0.0; break;
            case 0x30: if (sp >= 2) { stack[sp-2] += stack[sp-1]; sp--; } break;
            case 0x40: if (sp >= 2) { stack[sp-2] -= stack[sp-1]; sp--; } break;
            case 0x50: if (sp >= 2) { stack[sp-2] *= stack[sp-1]; sp--; } break;
            case 0x60: if (sp >= 2 && stack[sp-1] != 0.0) { stack[sp-2] /= stack[sp-1]; sp--; } break;
            case 0x70: if (sp >= 1) stack[sp-1] = fabs(stack[sp-1]); break;
            case 0x80: if (sp >= 2) { stack[sp-2] = stack[sp-2] > stack[sp-1] ? 1.0 : 0.0; sp--; } break;
            case 0x90: if (sp >= 2) { stack[sp-2] = stack[sp-2] < stack[sp-1] ? 1.0 : 0.0; sp--; } break;
            case 0xa0: if (sp >= 1 && (op & 1)) stack[sp++] = stack[sp-1]; break;
            default: break;
        }
    }
    return sp > 0 && stack[sp - 1] != 0.0;
}
