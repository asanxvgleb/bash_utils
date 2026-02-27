#ifndef S21_CAT_H
#define S21_CAT_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int b_flag;
  int e_flag;
  int n_flag;
  int s_flag;
  int t_flag;
  int v_flag;
  int E_flag;
} Flags;

void print_line(const char* line, Flags* flags, int number);
int parse_flags(int argc, char* argv[], Flags* flags);
void process_file(FILE* file, Flags* flags);
void print_nonprintable_char(unsigned char c);
void parse_long_flags(char* argv[], Flags* flags, int idx);

#endif