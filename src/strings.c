#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>

#include "arena.h"

char *concat(mem_arena *arena, int count, ...)
{
    va_list args;

    size_t total_len = 0;
    va_start(args, count);
    for (int i = 0; i < count; i++)
    {
        char *str = va_arg(args, char *);
        total_len += strlen(str);
    }
    va_end(args);

    char *ret = PUSH_ARRAY(arena, char, total_len + 1);
    if (ret == NULL)
    {
        return NULL;
    }

    size_t pos = 0;
    va_start(args, count);
    for (int i = 0; i < count; i++)
    {
        char *str = va_arg(args, char *);
        size_t len = strlen(str);
        memcpy(ret + pos, str, len);
        pos += len;
    }
    va_end(args);

    ret[pos] = '\0';
    return ret;
}

bool is_whitespace(char c)
{
    return c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\f' || c == '\v';
}

char *trim_internal(mem_arena *arena, char *s, bool trim_left, bool trim_right)
{
    // Move the pointer forward to skip leading whitespace
    char *start = s;
    if (trim_left)
    {
        while (is_whitespace(*start))
        {
            start++;
        }
    }

    // If the string is entirely whitespace, return an empty string
    if (*start == '\0')
    {
        char *ret = PUSH_ARRAY(arena, char, 1);
        ret[0] = '\0';
        return ret;
    }

    // Find the end of the string
    char *end = start + strlen(start) - 1;

    // Move the end pointer backward to skip trailing whitespace
    if (trim_right)
    {
        while (end > start && is_whitespace(*end))
        {
            end--;
        }
    }

    // Calculate the length of the trimmed string
    size_t len = end - start + 1;

    // Allocate memory for the new string using the arena
    char *ret = PUSH_ARRAY(arena, char, len + 1);
    if (ret == NULL)
    {
        return NULL;
    }

    // Copy the trimmed content to the new string
    memcpy(ret, start, len);
    ret[len] = '\0';

    return ret;
}

char *trim(mem_arena *arena, char *s)
{
    return trim_internal(arena, s, 1, 1);
}

char *trim_left(mem_arena *arena, char *s)
{
    return trim_internal(arena, s, 1, 0);
}

char *trim_right(mem_arena *arena, char *s)
{
    return trim_internal(arena, s, 0, 1);
}

char *left_pad(mem_arena *arena, char *s, char pad_char, u32 total_len)
{
    size_t s_len = strlen(s);

    // If the string is already longer than or equal to total_len, return a copy
    if (s_len >= total_len)
    {
        char *ret = PUSH_ARRAY(arena, char, s_len + 1);
        if (ret == NULL)
        {
            return NULL;
        }
        memcpy(ret, s, s_len + 1);
        return ret;
    }

    // Calculate how many padding characters we need
    u32 pad_count = total_len - s_len;

    // Allocate memory for the padded string
    char *ret = PUSH_ARRAY(arena, char, total_len + 1);
    if (ret == NULL)
    {
        return NULL;
    }

    // Fill the left side with padding characters
    for (u32 i = 0; i < pad_count; i++)
    {
        ret[i] = pad_char;
    }

    // Copy the original string after the padding
    memcpy(ret + pad_count, s, s_len);
    ret[total_len] = '\0';

    return ret;
}

char *right_pad(mem_arena *arena, char *s, char pad_char, u32 total_len)
{
    size_t s_len = strlen(s);

    // If the string is already longer than or equal to total_len, return a copy
    if (s_len >= total_len)
    {
        char *ret = PUSH_ARRAY(arena, char, s_len + 1);
        if (ret == NULL)
        {
            return NULL;
        }
        memcpy(ret, s, s_len + 1);
        return ret;
    }

    // Calculate how many padding characters we need
    u32 pad_count = total_len - s_len;

    // Allocate memory for the padded string
    char *ret = PUSH_ARRAY(arena, char, total_len + 1);
    if (ret == NULL)
    {
        return NULL;
    }

    // Copy the original string first
    memcpy(ret, s, s_len);

    // Fill the right side with padding characters
    for (u32 i = 0; i < pad_count; i++)
    {
        ret[s_len + i] = pad_char;
    }

    ret[total_len] = '\0';

    return ret;
}

char *substr(mem_arena *arena, char *s, u32 start, u32 end)
{
    size_t s_len = strlen(s);

    // Clamp start and end to valid bounds
    if (start >= s_len)
        start = s_len;
    if (end > s_len)
        end = s_len;

    // If start is after end, return empty string
    if (start >= end)
    {
        char *ret = PUSH_ARRAY(arena, char, 1);
        if (ret == NULL)
        {
            return NULL;
        }
        ret[0] = '\0';
        return ret;
    }

    // Calculate substring length
    u32 len = end - start;

    // Allocate memory for the substring
    char *ret = PUSH_ARRAY(arena, char, len + 1);
    if (ret == NULL)
    {
        return NULL;
    }

    // Copy the substring
    memcpy(ret, s + start, len);
    ret[len] = '\0';

    return ret;
}

int indexof(char *s, char c)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == c)
        {
            return i;
        }
    }
    return -1;
}

bool contains(char *s, char c)
{
    return indexof(s, c) != -1;
}

bool starts_with(char *s, char c)
{
    return s[0] == c;
}

bool ends_with(char *s, char c)
{
    while (*s != '\0')
    {
        s++;
    }
    s--;
    return *s == c;
}

bool eq_ignore_case(char *a, char *b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        char ca = a[i];
        char cb = b[i];

        // Convert to lowercase for comparison
        if (ca >= 'A' && ca <= 'Z')
        {
            ca = ca + ('a' - 'A');
        }
        if (cb >= 'A' && cb <= 'Z')
        {
            cb = cb + ('a' - 'A');
        }

        if (ca != cb)
        {
            return 0;
        }

        i++;
    }

    // Both strings must be at the end to be equal
    return a[i] == '\0' && b[i] == '\0';
}

typedef struct
{
    char **parts;
    int num_parts;
} str_split;

str_split split(mem_arena *arena, char *s, char *pat)
{
    str_split ret = {0};

    if (s == NULL || pat == NULL || *pat == '\0')
    {
        return ret;
    }

    size_t pat_len = strlen(pat);

    // First pass: count how many parts we'll have
    int count = 1; // At least one part
    char *p = s;
    while ((p = strstr(p, pat)) != NULL)
    {
        count++;
        p += pat_len;
    }

    // Allocate the array of string pointers
    ret.parts = PUSH_ARRAY(arena, char *, count);
    if (ret.parts == NULL)
    {
        return ret;
    }
    ret.num_parts = count;

    // Second pass: extract each part
    char *start = s;
    int idx = 0;

    while (idx < count - 1)
    {
        char *end = strstr(start, pat);
        if (end == NULL)
        {
            break;
        }

        size_t len = end - start;
        ret.parts[idx] = PUSH_ARRAY(arena, char, len + 1);
        if (ret.parts[idx] == NULL)
        {
            ret.num_parts = 0;
            return ret;
        }

        memcpy(ret.parts[idx], start, len);
        ret.parts[idx][len] = '\0';

        start = end + pat_len;
        idx++;
    }

    // Last part (everything remaining)
    size_t len = strlen(start);
    ret.parts[idx] = PUSH_ARRAY(arena, char, len + 1);
    if (ret.parts[idx] == NULL)
    {
        ret.num_parts = 0;
        return ret;
    }

    memcpy(ret.parts[idx], start, len + 1);

    return ret;
}
