#include "tideglass/tg.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    const char *log = "1,1.2,31.0,12.2,4.0,1,pool-a\n2,1.4,30.8,12.0,4.1,0,pool-a\n";
    tg_session *s = tg_session_new("morning-transect");
    tg_session_apply_log(s, (const uint8_t *)log, strlen(log));
    tg_catalog cat; tg_catalog_init(&cat); tg_reference_catalog_seed(&cat, "north");
    char *nb = tg_export_notebook(s, &cat);
    fputs(nb, stdout);
    tg_free(nb); tg_catalog_free(&cat); tg_session_free(s);
    return 0;
}
