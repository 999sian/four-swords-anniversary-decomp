#include "font_decoders.h"

// NFTR encoding indices: UTF-8, UTF-16, Shift-JIS, single-byte text.
// The following three all-ones ROM words stay in the generated residual:
// this consumer does not establish their role or include them in its table.
extern "C" {
SDKFontDecoder data_020df104[4] = {
    func_020c6f40,
    func_020c6f2c,
    (SDKFontDecoder)func_020c6fb0,
    func_020c7004
};
}
