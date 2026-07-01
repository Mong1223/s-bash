#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Функция для выполнения команды и получения её вывода
char *get_command_output(const char *cmd) {
  char buffer[1024];
  size_t output_len = 0;
  char *output = malloc(1);  // Начальное выделение памяти
  if (!output) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  output[0] = '\0';  // Инициализация пустой строки

  // Открываем пайп для захвата stdout и stderr
  char full_cmd[2048];
  snprintf(full_cmd, sizeof(full_cmd), "%s 2>&1",
           cmd);  // Перенаправляем stderr в stdout

  FILE *pipe = popen(full_cmd, "r");
  if (!pipe) {
    perror("Error opening pipe");
    free(output);
    exit(EXIT_FAILURE);
  }

  // Считываем данные из пайпа
  while (fgets(buffer, sizeof(buffer), pipe)) {
    size_t buffer_len = strlen(buffer);
    char *new_output = realloc(output, output_len + buffer_len + 1);
    if (!new_output) {
      perror("realloc");
      free(output);
      pclose(pipe);
      exit(EXIT_FAILURE);
    }
    output = new_output;
    strcpy(output + output_len, buffer);  // Копируем данные
    output_len += buffer_len;
  }

  // Закрываем пайп
  int ret_code = pclose(pipe);
  // if (ret_code != 0) {
  //     fprintf(stderr, "Command '%s' failed with code %d\n", cmd, ret_code);
  // }

  return output;
}

// Функция для сравнения результатов двух команд
int compare_outputs(const char *cmd1, const char *cmd2) {
  char *output1 = get_command_output(cmd1);  // Вывод команды s21_cat
  char *output2 = get_command_output(cmd2);  // Вывод команды cat

  // Сравниваем результаты
  int result = strcmp(output1, output2);

  if (result == 0) {
    printf("Test passed: %s\n", cmd1);
    // printf("Expected: \n%s", output2);
    // printf("Got: \n%s\n", output1);
  } else {
    printf("Test failed: \n%s\n", cmd1);
    printf("Expected: \n%s", output2);
    printf("Got: \n%s\n", output1);
  }

  // Освобождение памяти
  free(output1);
  free(output2);

  return result;
}

int main() {
  // Тест 1: Обычный файл
  printf("1 ");
  compare_outputs("./s21_cat 1.txt", "cat 1.txt");

  // Тест 2: Опция -b (номер строк, пропуская пустые)
  printf("2 ");
  compare_outputs("./s21_cat -b 1.txt", "cat -b 1.txt");

  // Тест 3: Опция --number-nonblank
  printf("3 ");
  // compare_outputs("./s21_cat --number-nonblank 1.txt",
  //                 "cat --number-nonblank 1.txt");

  // Тест 4: Опция -e (отображение символов конца строки)
  printf("4 ");
  compare_outputs("./s21_cat -e 1.txt", "cat -e 1.txt");

  // Тест 5: Опция -E (только символы конца строки)
  // printf("5 ");
  // compare_outputs("./s21_cat -E 1.txt", "cat -E 1.txt");

  // Тест 6: Опция -n (нумерация всех строк)
  printf("6 ");
  compare_outputs("./s21_cat -n 1.txt", "cat -n 1.txt");

  // Тест 7: Опция --number
  // printf("7 ");
  // compare_outputs("./s21_cat --number 1.txt", "cat --number 1.txt");

  // Тест 8: Опция -s (удаление повторяющихся пустых строк)
  printf("8 ");
  compare_outputs("./s21_cat -s 1.txt", "cat -s 1.txt");

  // Тест 9: Опция --squeeze-blank
  printf("9 ");
  // compare_outputs("./s21_cat --squeeze-blank 1.txt",
  //                 "cat --squeeze-blank 1.txt");

  // Тест 10: Опция -t (отображение табуляций и конца строки)
  printf("10 ");
  compare_outputs("./s21_cat -t 1.txt", "cat -t 1.txt");

  // Тест 11: Опция -T (только табуляции)
  printf("11 ");
  // compare_outputs("./s21_cat -T 1.txt", "cat -T 1.txt");

  // Тест 12: Несколько файлов
  printf("12 ");
  compare_outputs("./s21_cat 1.txt 2.txt", "cat 1.txt 2.txt");

  // Тест 13: Ошибка из-за несуществующего файла
  printf("13 ");
  compare_outputs("./s21_cat 1.tx 2.txt", "cat 1.tx 2.txt");

  // Тест 14: Опция -n для нескольких файлов
  printf("14 ");
  compare_outputs("./s21_cat -n 1.txt 2.txt", "cat -n 1.txt 2.txt");

  // Дополнительные тесты:
  // Тест 15: Пустой файл
  printf("15 ");
  compare_outputs("./s21_cat empty.txt", "cat empty.txt");

  // Тест 16: Несуществующий файл
  printf("16 ");
  compare_outputs("./s21_cat nonexistent.txt", "cat nonexistent.txt");

  // Тест 17: Комбинация нескольких опций
  printf("17 ");
  compare_outputs("./s21_cat -n -e 1.txt", "cat -n -e 1.txt");

  // Тест 18: Несколько пустых строк и опция -s
  printf("18 ");
  compare_outputs("./s21_cat -s 1.txt", "cat -s 1.txt");

  // Тест 19: Комбинация опций -T и -E
  // printf("19 ");
  // compare_outputs("./s21_cat -T -E 1.txt", "cat -T -E 1.txt");

  // Тест 20: Длинные строки
  printf("20 ");
  compare_outputs("./s21_cat long_lines.txt", "cat long_lines.txt");

  return 0;
}
