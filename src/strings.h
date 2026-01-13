#ifndef STRINGS_H
#define STRINGS_H

#include "arena.h"

char *concat(mem_arena *arena, int count, ...);
bool is_whitespace(char c);
char *trim_internal(mem_arena *arena, char *s, bool trim_left, bool trim_right);
char *trim(mem_arena *arena, char *s);
char *trim_left(mem_arena *arena, char *s);
char *trim_right(mem_arena *arena, char *s);
char *left_pad(mem_arena *arena, char *s, char pad_char, u32 total_len);
char *right_pad(mem_arena *arena, char *s, char pad_char, u32 total_len);
char *substr(mem_arena *arena, char *s, u32 start, u32 end);
int indexof(char *s, char c);
bool contains(char *s, char c);
bool starts_with(char *s, char c);
bool ends_with(char *s, char c);
bool eq_ignore_case(char *a, char *b);

typedef struct
{
    char **parts;
    int num_parts;
} str_split;

str_split split(mem_arena *arena, char *s, char *pat);

#endif
