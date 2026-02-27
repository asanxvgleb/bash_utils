#ifndef S21_GREP_H
#define S21_GREP_H

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool igrnore_flag;
  bool invert_flag;
  bool count_only_flag;
  bool files_with_matches_flag;
  bool line_numbers_flag;
  bool pattern_from_arg_flag;
} GrepFlags;

typedef struct {
  int count;
  const char **patterns;
} Patterns;

int parse_flags(int argc, char *argv[], GrepFlags *flags, Patterns *patterns);
void process_file(FILE *file, GrepFlags *flags, Patterns *patterns,
                  const char *filename, int file_count);
bool check_match(const char *line, const char *pattern, GrepFlags *flags);
void to_lower(char *str);
void conflict_resolution(GrepFlags *flags);

#endif