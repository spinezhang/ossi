#include "safe_string.h"

char *strnstr(const char *haystack, const char *needle, size_t len) {
    if (haystack == NULL || needle == NULL) {
        return NULL;
    }

    size_t needleLen = strlen(needle);

    if (needleLen == 0) {
        return (char *)haystack;
    }

    if (len < needleLen) {
        return NULL;
    }

    for (size_t i = 0; i <= len - needleLen; i++) {
        if (strncmp(haystack + i, needle, needleLen) == 0) {
            return (char *)(haystack + i);
        }
    }

    return NULL;
}
