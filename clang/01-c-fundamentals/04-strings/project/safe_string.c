#include <stdio.h>
#include <string.h>

// TODO: Implement safe string copy (like BSD strlcpy)
//       Copy src into dst, always null-terminate
//       Return the length src (to detect truncation)
//       If dstsize is 0, return strlen(src) and write nothing
size_t strlcpy(char *dst, const char *src, size_t dstsize)
{
    // TODO
    return 0;
}

// TODO: Implement safe string append (like BSD strlcat)
//       Append src to end of dst, always null-terminate
//       Return the total length it tried to create
size_t strlcat(char *dst, const char *src, size_t dstsize)
{
    // TODO
    return 0;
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

    // Test truncation
    char small[5] = {0};
    ret = strlcpy(small, "hello world", sizeof(small));
    printf("truncated: '%s' (returned %zu)\n", small, ret);

    return 0;
}
