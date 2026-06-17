#include <stdio.h>
#include <string.h>

size_t strlcpy(char *dst, const char *src, size_t dstsize)
{
    size_t srclen = strlen(src);

    if (dstsize > 0) {
        size_t copylen = srclen < dstsize - 1 ? srclen : dstsize - 1;
        memcpy(dst, src, copylen);
        dst[copylen] = '\0';
    }

    return srclen;
}

size_t strlcat(char *dst, const char *src, size_t dstsize)
{
    size_t dstlen = 0;
    while (dstlen < dstsize && dst[dstlen] != '\0') {
        dstlen++;
    }
    size_t srclen = strlen(src);

    if (dstlen == dstsize) {
        return dstsize + srclen;
    }

    if (srclen < dstsize - dstlen) {
        memcpy(dst + dstlen, src, srclen);
        dst[dstlen + srclen] = '\0';
    } else {
        memcpy(dst + dstlen, src, dstsize - dstlen - 1);
        dst[dstsize - 1] = '\0';
    }

    return dstlen + srclen;
}

int main(void)
{
    char buf[16] = {0};

    size_t ret = strlcpy(buf, "hello world", sizeof(buf));
    printf("strlcpy: '%s' (returned %zu, truncated: %s)\n",
           buf, ret, ret >= sizeof(buf) ? "yes" : "no");

    ret = strlcat(buf, "!!!", sizeof(buf));
    printf("strlcat: '%s' (returned %zu, truncated: %s)\n",
           buf, ret, ret >= sizeof(buf) ? "yes" : "no");

    char small[5] = {0};
    ret = strlcpy(small, "hello world", sizeof(small));
    printf("truncated: '%s' (returned %zu)\n", small, ret);

    return 0;
}
