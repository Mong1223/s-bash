#include "grep.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
  int file_start_index = 1;
  arguments my_opt = {0};
  my_opt.patterns = NULL;
  my_opt.pattern_count = 0;

  // Разбор аргументов командной строки
  if (opt_parser(&my_opt, &file_start_index, argc, argv)) {
    if (!grep_start(my_opt, file_start_index, argc, argv)) {
      printf("error");
    }
  }

  return 0;
}

int opt_parser(arguments *my_opt, int *file_start_index, int argc,
               char *argv[]) {
  int success = 1;  // Флаг успеха

  for (int i = 1; i < argc && success; i++) {
    if (argv[i][0] == '-') {
      for (size_t j = 1; argv[i][j] != '\0' && success; j++) {
        int key = 0;
        switch (argv[i][j]) {
          case 'e':
            my_opt->e = 1;
            if (i + 1 < argc) {
              my_opt->patterns =
                  realloc(my_opt->patterns,
                          (my_opt->pattern_count + 1) * sizeof(char *));
              if (my_opt->patterns) {
                my_opt->patterns[my_opt->pattern_count] = my_strdup(argv[++i]);
                if (my_opt->patterns[my_opt->pattern_count]) {
                  my_opt->pattern_count++;
                  key = 1;
                } else {
                  fprintf(stderr, "Error: Memory allocation failed.\n");
                  success = 0;
                }
              } else {
                fprintf(stderr, "Error: Memory allocation failed.\n");
                success = 0;
              }
            } else {
              fprintf(stderr, "Error: Option -e requires a pattern.\n");
              success = 0;
            }
            break;
          case 'i':
            my_opt->i = 1;
            break;
          case 'v':
            my_opt->v = 1;
            break;
          case 'c':
            my_opt->c = 1;
            break;
          case 'l':
            my_opt->l = 1;
            break;
          case 'n':
            my_opt->n = 1;
            break;
          case 'h':
            my_opt->h = 1;
            break;
          case 's':
            my_opt->s = 1;
            break;
          case 'o':
            my_opt->o = 1;
            break;
          case 'f':
            my_opt->f = 1;
            if (i + 1 < argc) {
              load_patterns_from_file(my_opt, argv[++i]);
              key = 1;

            } else {
              fprintf(stderr,
                      "grep: option requires an argument -- 'f'\nUsage: grep "
                      "[OPTION]... PATTERNS [FILE]...\nTry 'grep --help' for "
                      "more information.\n");
              success = 0;
            }
            break;
          default:
            fprintf(
                stderr,
                "grep: invalid option -- '%c'\nUsage: grep [OPTION]... "
                "PATTERNS [FILE]...\nTry 'grep --help' for more information.\n",
                argv[i][j]);
            success = 0;
        }
        if (key) {
          break;
        }
      }
    } else {
      *file_start_index = i;
      break;
    }
  }

  // Единственная точка выхода
  return success;
}

int grep_start(arguments my_opt, int file_start_index, int argc, char *argv[]) {
  // Если нет опции -e
  if (!my_opt.e && file_start_index < argc && !my_opt.f) {
    my_opt.patterns =
        realloc(my_opt.patterns, (my_opt.pattern_count + 1) * sizeof(char *));
    my_opt.patterns[my_opt.pattern_count] = my_strdup(argv[file_start_index++]);
    my_opt.pattern_count++;
  }
  int count_f = 1;
  if (file_start_index + 1 == argc) {
    count_f = 0;
  }
  // Обработка файлов

  for (int i = file_start_index; i < argc; i++) {
    process_file(argv[i], my_opt, count_f);
    // printf("\n");
  }

  // Освобождаем память
  for (int i = 0; i < my_opt.pattern_count; i++) {
    free(my_opt.patterns[i]);
  }
  free(my_opt.patterns);

  return 1;
}

// Функция загрузки шаблонов из файла
void load_patterns_from_file(arguments *my_opt, const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    perror("Error opening pattern file");
    exit(1);
  }
  //
  char line[1024];  // Буфер фиксированного размера
  while (fgets(line, sizeof(line), file)) {
    line[strcspn(line, "\n")] = '\0';  // Убираем символ новой строки
    my_opt->patterns =
        realloc(my_opt->patterns, (my_opt->pattern_count + 1) * sizeof(char *));
    if (!my_opt->patterns) {
      fprintf(stderr, "Ошибка выделения памяти\n");
      exit(EXIT_FAILURE);
    }
    my_opt->patterns[my_opt->pattern_count] = my_strdup(line);
    my_opt->pattern_count++;
  }
  fclose(file);
}

// Загрузка файла
FILE *open_file(const char *filename, int silent) {
  FILE *file = fopen(filename, "r");
  if (!file && !silent) {
    // printf("grep: %s: ",filename);
    // perror("");
    fprintf(stderr, "grep: %s: No such file or directory\n", filename);
  }
  return file;
}

// Компиляция регулярных выражений
regex_t *compile_patterns(arguments my_opt) {
  regex_t *regex_list = malloc(my_opt.pattern_count * sizeof(regex_t));
  if (!regex_list) return NULL;

  int reg_flags = my_opt.i ? REG_ICASE | REG_EXTENDED : REG_EXTENDED;
  for (int i = 0; i < my_opt.pattern_count; i++) {
    if (regcomp(&regex_list[i], my_opt.patterns[i], reg_flags)) {
      fprintf(stderr, "Error compiling regex: %s\n", my_opt.patterns[i]);
      for (int j = 0; j < i; j++) {
        regfree(&regex_list[j]);
      }
      free(regex_list);
      return NULL;
    }
  }
  return regex_list;
}

// Освобождение регулярных выражений
void free_patterns(regex_t *regex_list, int count) {
  for (int i = 0; i < count; i++) {
    regfree(&regex_list[i]);
  }
  free(regex_list);
}

int process_line(const char *line, int line_number, arguments my_opt,
                 regex_t *regex_list, const char *filename, int *total_matches,
                 int count_f) {
  int match = 0;

  // Проверяем строки на совпадение
  for (int i = 0; i < my_opt.pattern_count; i++) {
    if (!regexec(&regex_list[i], line, 0, NULL, 0)) {
      match = 1;
      break;
    }
  }

  // Инвертируем результат при флаге -v
  if (my_opt.v) match = !match;

  if (match) {
    (*total_matches)++;
    if (!my_opt.c && !my_opt.l) {
      if (!my_opt.h && filename && count_f) printf("%s:", filename);
      if (my_opt.n && !my_opt.o) printf("%d:", line_number);
      if (line[strlen(line) - 1] != '\n' && !my_opt.o) {
        printf("%s\n", line);
      } else {
        if (!my_opt.o) {
          printf("%s", line);
        }
      }

      if (my_opt.o) {
        for (int i = 0; i < my_opt.pattern_count; i++) {
          regmatch_t pmatch;
          const char *current_line = line;
          while (!regexec(&regex_list[i], current_line, 1, &pmatch, 0)) {
            // printf("%d:", line_number);
            printf("%.*s\n", (int)(pmatch.rm_eo - pmatch.rm_so),
                   current_line + pmatch.rm_so);
            current_line += pmatch.rm_eo;
          }
        }
      }
    }
  }
  return match;
}

// Обработка файла
int process_file(const char *filename, arguments my_opt, int count_f) {
  FILE *file = open_file(filename, my_opt.s);
  if (!file) return 1;

  regex_t *regex_list = compile_patterns(my_opt);
  if (!regex_list) {
    fclose(file);
    return 1;
  }

  int total_matches = 0;
  int found = 0;

  int line_number = 0;
  //
  char line[1024];  // Буфер фиксированного размера
  while (fgets(line, sizeof(line), file)) {
    line[strcspn(line, "\n")] = '\0';  // Убираем символ новой строки
    line_number++;
    if (process_line(line, line_number, my_opt, regex_list, filename,
                     &total_matches, count_f)) {
      found = 1;
    }
  }

  if (my_opt.c) {
    if (!my_opt.h && filename && count_f) printf("%s:", filename);
    printf("%d\n", total_matches);
  }
  if (my_opt.l && found) {
    printf("%s\n", filename);
  }

  // free(line);
  free_patterns(regex_list, my_opt.pattern_count);
  if (file != stdin) fclose(file);
  return found ? 0 : 1;
}

char *my_strdup(const char *str) {
  char *copy = malloc(strlen(str) + 1);
  if (copy) {
    strcpy(copy, str);
  }
  return copy;
}