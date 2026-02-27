#include "s21_grep.h"

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("n/a");
    return 1;
  }
  GrepFlags flags = {false};
  Patterns patterns;
  patterns.count = 0;
  patterns.patterns = malloc(sizeof(char *) * argc);

  int index = parse_flags(argc, argv, &flags, &patterns);
  int file_count = argc - index;
  if (index >= argc) {
    printf("n/a");
    return 1;
  }

  for (int i = index; i < argc; i++) {
    FILE *file = fopen(argv[i], "r");
    if (file == NULL) {
      perror(argv[i]);
      return 1;
    }
    process_file(file, &flags, &patterns, argv[i], file_count);
    fclose(file);
  }

  free(patterns.patterns);
  return 0;
}

int parse_flags(int argc, char *argv[], GrepFlags *flags, Patterns *patterns) {
  int idx;
  for (idx = 1; idx < argc; idx++) {
    if (argv[idx][0] != '-') break;
    for (int j = 1; argv[idx][j] != '\0'; j++) {
      switch (argv[idx][j]) {
        case 'i':
          flags->igrnore_flag = true;
          break;
        case 'v':
          flags->invert_flag = true;
          break;
        case 'c':
          flags->count_only_flag = true;
          break;
        case 'l':
          flags->files_with_matches_flag = true;
          break;
        case 'n':
          flags->line_numbers_flag = true;
          break;
        case 'e':
          flags->pattern_from_arg_flag = true;
          const char *pattern = NULL;
          if (argv[idx][j + 1] != '\0') {
            pattern = &argv[idx][j + 1];
            j = (int)strlen(argv[idx]) - 1;
          } else if (idx + 1 < argc) {
            idx++;
            pattern = argv[idx];
            j = (int)strlen(argv[idx]) - 1;
          } else {
            printf("Missing pattern after -e");
            return -1;
          }
          patterns->patterns[patterns->count++] = pattern;
          break;
        default:
          printf("Invalid flag: %c", argv[idx][j]);
      }
    }
  }
  conflict_resolution(flags);
  if (!flags->pattern_from_arg_flag) {
    patterns->patterns[patterns->count++] = argv[idx];
    idx++;
  }
  return idx;
}

void conflict_resolution(GrepFlags *flags) {
  if (flags->count_only_flag) {
    flags->line_numbers_flag = false;
  }
  if (flags->files_with_matches_flag) {
    flags->count_only_flag = false;
    flags->line_numbers_flag = false;
  }
}

void process_file(FILE *file, GrepFlags *flags, Patterns *patterns,
                  const char *filename, int file_count) {
  char buffer[1024];
  int line_counter = 0;
  int match_counter = 0;
  while (fgets(buffer, sizeof(buffer), file)) {
    line_counter++;
    bool matches = false;
    for (int j = 0; j < patterns->count; j++) {
      if (check_match(buffer, patterns->patterns[j], flags)) {
        matches = true;
        break;
      }
    }
    if ((flags->invert_flag && !matches) || (!flags->invert_flag && matches)) {
      if (flags->files_with_matches_flag) {
        printf("%s\n", filename);
        return;
      }
      match_counter++;
      if (!flags->count_only_flag) {
        if (flags->line_numbers_flag) {
          printf("%d:%s", line_counter, buffer);
        } else {
          if (patterns->count > 1 && file_count > 1) {
            printf("%s:%s", filename, buffer);
          } else
            printf("%s", buffer);
        }
      }
    }
  }
  if (flags->count_only_flag) {
    printf("%d\n", match_counter);
  }
}

bool check_match(const char *line, const char *pattern, GrepFlags *flags) {
  if (flags->igrnore_flag) {
    char line_low[1024], pattern_low[1024];
    strncpy(line_low, line, sizeof(line_low) - 1);
    strncpy(pattern_low, pattern, sizeof(pattern_low) - 1);
    pattern_low[sizeof(pattern_low) - 1] = '\0';
    line_low[sizeof(line_low) - 1] = '\0';
    to_lower(line_low);
    to_lower(pattern_low);
    return strstr(line_low, pattern_low) != NULL;
  } else
    return strstr(line, pattern) != NULL;
}

void to_lower(char *str) {
  for (int i = 0; str[i] != '\0'; i++) {
    str[i] = tolower(str[i]);
  }
}