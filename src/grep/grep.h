#ifndef GREP_H
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

typedef struct arguments {
  int e, i, v, c, l, n, h, s, f, o;  // Флаги
  char **patterns;                   // Массив строк-шаблонов
  int pattern_count;                 // Количество шаблонов
} arguments;

// Прототипы функций
int opt_parser(arguments *my_opt, int *file_start_index, int argc,
               char *argv[]);
// arguments opt_parser(arguments my_opt, int *file_start_index, int argc,
//                      char *argv[]);
void load_patterns_from_file(arguments *my_opt, const char *filename);
int grep_start(arguments my_opt, int file_start_index, int argc, char *argv[]);
FILE *open_file(const char *filename, int silent);
regex_t *compile_patterns(arguments my_opt);
void free_patterns(regex_t *regex_list, int count);
int process_line(const char *line, int line_number, arguments my_opt,
                 regex_t *regex_list, const char *filename, int *total_matches,
                 int count_f);
int process_file(const char *filename, arguments my_opt, int count_f);
char *my_strdup(const char *str);