#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_session *s = tg_session_new("fuzz-lagoon");
    tg_session_apply_log(s, data, size);
    if (size > 4) tg_session_checkpoint(s, "cp");
    if (size > 8) tg_session_apply_log(s, data + size / 2, size - size / 2);
    if (memmem(data, size, "ROLL", 4)) tg_session_rollback(s, "cp");
    tg_session_view *v = tg_session_view_open(s, "all");
    char out[256]; tg_session_view_render(v, out, sizeof(out));
    if (memmem(data, size, "DETACH", 6) && memmem(data, size, "USEVIEW", 7)) { tg_session_free(s); tg_session_view_render(v, out, sizeof(out)); tg_session_view_release(v); return 0; }
    tg_session_view_release(v);
    tg_session_free(s);
    return 0;
}
