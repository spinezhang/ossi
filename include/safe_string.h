#ifndef SAFE_STRING_H
#define SAFE_STRING_H

#include <stddef.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * strnstr - Locate a substring in a string, limited to the first 'len' characters.
 * @haystack: The string to search in.
 * @needle: The substring to search for.
 * @len: The maximum number of characters to search in haystack.
 *
 * This function behaves like strstr(), but only searches within the first 'len'
 * characters of 'haystack'. If 'needle' is found within that limit, a pointer to
 * the first occurrence is returned. Otherwise, NULL is returned.
 *
 * If 'needle' is an empty string, 'haystack' is returned.
 * If 'len' is 0 or 'haystack' is NULL, NULL is returned (assuming needle is not empty).
 *
 * Note: This is similar to the BSD strnstr() function.
 */
char *strnstr(const char *haystack, const char *needle, size_t len);

#ifdef __cplusplus
}
#endif

#endif