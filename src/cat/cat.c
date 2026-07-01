#include "cat.h"

int main(int argc, char *argv[]) {
  int file_start_index = 1;
  my_options my_opt = {0};
  // read options
  my_opt = opt_parser(my_opt, &file_start_index, argc, argv);

  // open files
  for (int i = file_start_index; i < argc; i++) {
    int line_number = 1;
    FILE *file = fopen(argv[i], "r");
    if (!file) {
      fprintf(stderr, "cat: %s: No such file or directory\n", argv[i]);
      // perror("cat: %s",argv[i]);
      continue;
    }
    line_number = process_file(file, my_opt, line_number);
    fclose(file);
  }

  return 0;
}

my_options opt_parser(my_options my_opt, int *file_start_index, int argc,
                      char *argv[]) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (strcmp(argv[i], "--number-nonblank") == 0) {
        my_opt.flag_b = 1;
      } else if (strcmp(argv[i], "--number") == 0) {
        my_opt.flag_n = 1;
      } else if (strcmp(argv[i], "--squeeze-blank") == 0) {
        my_opt.flag_s = 1;
      } else {
        // Разбираем короткие флаги
        for (size_t j = 1; argv[i][j] != '\0'; j++) {
          switch (argv[i][j]) {
            case 'b':
              my_opt.flag_b = 1;
              break;
            case 'E':
              my_opt.flag_e = 1;
              my_opt.flag_v = 0;
              break;
            case 'e':
              my_opt.flag_e = 1;
              my_opt.flag_v = 1;
              break;
            case 'n':
              my_opt.flag_n = 1;
              break;
            case 's':
              my_opt.flag_s = 1;
              break;
            case 'T':
              my_opt.flag_t = 1;
              my_opt.flag_v = 0;
              break;
            case 't':
              my_opt.flag_t = 1;
              my_opt.flag_v = 1;
              break;
            case 'v':
              my_opt.flag_v = 1;
              break;
            default:
              fprintf(stderr, "Unknown option: -%c\n", argv[i][j]);
              exit(0);
          }
        }
      }
    } else {
      *file_start_index = i;
      break;
    }
  }
  return my_opt;
}

int process_file(FILE *file, my_options my_opt, int line_number) {
  char buffer[1024];
  int prev_empty = 0;

  while (fgets(buffer, sizeof(buffer), file)) {
    int is_empty = (buffer[0] == '\n');

    // Удаление повторяющихся пустых строк (-s)
    if (my_opt.flag_s && is_empty && prev_empty) {
      continue;
    }

    // Нумерация строк (-b, -n)
    if (my_opt.flag_b && !is_empty) {
      printf("%6d\t", line_number++);
    } else if (my_opt.flag_n && !my_opt.flag_b) {
      printf("%6d\t", line_number++);
    }

    // Обработка символов в строке
    for (size_t i = 0; buffer[i] != '\0'; i++) {
      if (my_opt.flag_t && buffer[i] == '\t') {
        printf("^I");
      } else if (my_opt.flag_e && buffer[i] == '\n') {
        printf("$\n");
      } else {
        print_visible(buffer[i], my_opt.flag_v);
      }
    }

    prev_empty = is_empty;
  }
  return line_number;
}

void print_visible(char ch, int flag_v) {
  if (flag_v) {
    if (ch >= 0 && ch < 32 && ch != '\n' && ch != '\t') {
      printf("^%c", ch + 64);
    } else if (ch == 127) {
      printf("^?");
    } else {
      putchar(ch);
    }
  } else {
    putchar(ch);
  }
}
