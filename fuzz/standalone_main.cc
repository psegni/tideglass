#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

int main(int argc, char **argv) {
    if (argc < 2) return LLVMFuzzerTestOneInput((const uint8_t *)"", 0);
    FILE *fp = fopen(argv[1], "rb");
    if (!fp) return 2;
    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return 2; }
    long n = ftell(fp);
    if (n < 0) { fclose(fp); return 2; }
    rewind(fp);
    uint8_t *buf = (uint8_t *)malloc(((size_t)n ? (size_t)n : 1u) + 1u);
    if (!buf) { fclose(fp); return 2; }
    size_t got = fread(buf, 1, (size_t)n, fp);
    fclose(fp);
    buf[got] = 0;
    int rc = LLVMFuzzerTestOneInput(buf, got);
    free(buf);
    return rc;
}
