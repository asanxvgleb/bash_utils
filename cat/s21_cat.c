#include "s21_cat.h"

int main(int argc, char* argv[]) {
  Flags flags = {0};
  int index = parse_flags(argc, argv, &flags);
  if (index >= argc) {
    process_file(stdin, &flags);
  } else {
    for (int i = index; i < argc; i++) {
      FILE* file = fopen(argv[i], "r");
      if (file == NULL) {
        printf("n/a");
        return 1;
      }
      process_file(file, &flags);
      fclose(file);
    }
  }
  return 0;
}

int parse_flags(int argc, char* argv[], Flags* flags) {
  int idx;
  for (idx = 1; idx < argc && argv[idx][0] == '-'; idx++) {
    if (argv[idx][1] == '-') {
      parse_long_flags(argv, flags, idx);
    } else {
      for (int j = 1; argv[idx][j] != '\0'; j++) {
        switch (argv[idx][j]) {
          case 'b':
            flags->b_flag = 1;
            break;
          case 'e':
            flags->e_flag = 1;
            flags->v_flag = 1;
            break;
          case 'n':
            flags->n_flag = 1;
            break;
          case 's':
            flags->s_flag = 1;
            break;
          case 't':
            flags->t_flag = 1;
            flags->v_flag = 1;
            break;
          case 'v':
            flags->v_flag = 1;
            break;
          case 'E':
            flags->E_flag = 1;
            break;
          case 'T':
            flags->t_flag = 1;
            break;
          default:
            printf("Invalid flags: %c", argv[idx][j]);
        }
      }
    }
    if (flags->b_flag) flags->n_flag = 0;
  }
  return idx;
}

void parse_long_flags(char* argv[], Flags* flags, int idx) {
  if (strcmp(argv[idx], "--number-nonblank") == 0) {
    flags->b_flag = 1;
  } else if (strcmp(argv[idx], "--number") == 0) {
    flags->n_flag = 1;
  } else if (strcmp(argv[idx], "--squeeze-blank") == 0) {
    flags->s_flag = 1;
  } else {
    printf("Invalid flag: %s", argv[idx]);
    return;
  }
}

void process_file(FILE* file, Flags* flags) {
  char buffer[1024];
  int line_counter = 1;
  int empty_line_counter = 0;
  while (fgets(buffer, sizeof(buffer), file)) {
    int is_blank = (buffer[0] == '\n' || buffer[0] == '\0');
    if (flags->s_flag && is_blank) {
      empty_line_counter++;
      if (empty_line_counter > 1) continue;
    } else {
      empty_line_counter = 0;
    }
    int print_number = 0;
    if (flags->b_flag) {
      if (!is_blank) {
        print_number = line_counter++;
      }
    } else if (flags->n_flag) {
      print_number = line_counter++;
    }
    print_line(buffer, flags, print_number);
  }
}

void print_line(const char* line, Flags* flags, int number) {
  if (number > 0) {
    printf("%6d\t", number);
  }
  for (const char* ptr = line; *ptr != '\0'; ptr++) {
    if ((flags->e_flag || flags->E_flag) && *ptr == '\n') {
      printf("$\n");
    } else if (flags->t_flag && *ptr == '\t') {
      printf("^I");
    } else if (flags->v_flag && !isprint(*ptr) && *ptr != '\n' &&
               *ptr != '\t') {
      print_nonprintable_char(*ptr);
    } else {
      putchar(*ptr);
    }
  }
}

void print_nonprintable_char(unsigned char c) {
  if (c < 32 && c != '\t' && c != '\n') {
    printf("^%c", c + 64); 
  } else if (c == 127) {
    printf("^?");
  } else if (c > 127) {
    printf("M-");
    c -= 128;
    if (c < 32 && c != '\t' && c != '\n') {
      printf("^%c", c + 64);
    } else if (c == 127) {
      printf("^?");
    } else {
      putchar(c);
    }
  } else {
    putchar(c);
  }
}
