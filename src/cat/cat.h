#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct my_options {
  int flag_b, flag_e, flag_n, flag_s, flag_t, flag_v;
} my_options;

int process_file(FILE *file, my_options my_opt, int line_number);
// int process_file(FILE *file, int flag_b, int flag_e, int flag_n, int flag_s,
// int flag_t, int flag_v, int line_number);
void print_visible(char ch, int flag_v);

my_options opt_parser(my_options my_opt, int *file_start_index, int argc,
                      char *argv[]);
