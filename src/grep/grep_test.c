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
  char *output1 = get_command_output(cmd1);  // Вывод команды s21_grep
  char *output2 = get_command_output(cmd2);  // Вывод команды grep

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
  printf("1 ");
  // Тест 1: -e Сравнение вывода для простого случая
  compare_outputs("./s21_grep -e 2 1.txt", "grep -e 2 1.txt");
  printf("2 ");
  // Тест 2: -i Сравнение вывода с игнорированием регистра
  compare_outputs("./s21_grep -i -e hel 1.txt", "grep -i -e hel 1.txt");
  printf("3 ");
  // Тест 3: -v Сравнение вывода с инверсией (-v)
  compare_outputs("./s21_grep -v -e 2 1.txt", "grep -v -e 2 1.txt");
  printf("4 ");
  // Тест 4: -n Сравнение вывода с номерами строк (-n)
  compare_outputs("./s21_grep -n -e 2 1.txt", "grep -n -e 2 1.txt");
  printf("5 ");
  // Тест 5: -c Сравнение вывода для подсчета совпадений (-c)
  compare_outputs("./s21_grep -c -e 2 1.txt", "grep -c -e 2 1.txt");
  printf("6 ");
  // Тест 6: -f Сравнение с загрузкой шаблонов из файла (-f)
  compare_outputs("./s21_grep -f 2.txt 1.txt", "grep -f 2.txt 1.txt");
  printf("7 ");
  // Тест 7: -l Сравнение с совпадающими файлами
  compare_outputs("./s21_grep -l 2 1.txt 2.txt", "grep -l 2 1.txt 2.txt");
  printf("8 ");
  // Тест 8: -h Сравнение без названий файлов
  compare_outputs("./s21_grep -h 2 1.txt 2.txt", "grep -h 2 1.txt 2.txt");
  printf("9 ");
  // Тест 9: Сравнение с несколькими файлами
  compare_outputs("./s21_grep -e 2 1.txt 2.txt", "grep -e 2 1.txt 2.txt");
  printf("10 ");
  // Тест 10: Без ключей
  compare_outputs("./s21_grep 2 1.txt 2.txt", "grep 2 1.txt 2.txt");
  printf("11 ");
  // Тест 11: Сравнение сложных ключей
  compare_outputs("./s21_grep -iv 2 1.txt 2.txt", "grep -iv 2 1.txt 2.txt");
  printf("12 ");
  // Тест 12: Сравнение без ошибок
  compare_outputs("./s21_grep 2 1.txt 2.txt", "grep 2 1.txt 2.txt");
  printf("13 ");
  // Тест 13: Сравнение с ошибкой
  compare_outputs("./s21_grep -s 2 1.tx 2.txt", "grep -s 2 1.tx 2.txt");
  // printf("14 ");
  // // Тест 14:
  // compare_outputs("./s21_grep -Q 2 1.tx 2.txt", "grep -Q 2 1.tx 2.txt");

  printf("15 ");
  // Тест 15:
  compare_outputs("./s21_grep -e 2 1.tx 2.txt", "grep -e 2 1.tx 2.txt");

  printf("16 ");
  // Тест 16: -o (вывод только совпадающих частей строк)
  compare_outputs("./s21_grep -o 2 1.txt", "grep -o 2 1.txt");

  // printf("17 ");
  // // Тест 17: -e с пустым шаблоном
  // compare_outputs("./s21_grep -e '' 1.txt", "grep -e '' 1.txt");

  printf("18 ");
  // Тест 18: Комбинация -i и -o
  compare_outputs("./s21_grep -io hel 1.txt", "grep -io hel 1.txt");

  printf("19 ");
  // Тест 19: Несуществующий файл
  compare_outputs("./s21_grep -e 2 nonexistent.txt",
                  "grep -e 2 nonexistent.txt");

  // printf("20 ");
  // // Тест 20: Проверка -q (без вывода на экран)
  // compare_outputs("./s21_grep -g 2 1.txt", "grep -g 2 1.txt");

  printf("21 ");
  // Тест 21: Пустой входной файл
  compare_outputs("./s21_grep -e 2 empty.txt", "grep -e 2 empty.txt");

  printf("22 ");
  // Тест 22: Проверка на наличие спецсимволов в шаблоне
  compare_outputs("./s21_grep -e '.*' 1.txt", "grep -e '.*' 1.txt");

  printf("23 ");
  // Тест 23: Поиск строки с пробелами
  compare_outputs("./s21_grep -e 'hello world' 1.txt",
                  "grep -e 'hello world' 1.txt");

  printf("24 ");
  // Тест 24: Поиск строк, содержащих цифры
  compare_outputs("./s21_grep -e '[0-9]' 1.txt", "grep -e '[0-9]' 1.txt");

  printf("25 ");
  // Тест 25: Проверка отсутствия совпадений
  compare_outputs("./s21_grep -e 'not_found' 1.txt",
                  "grep -e 'not_found' 1.txt");

  printf("26 ");
  // Тест 26: Комбинация нескольких ключей (-ivc)
  compare_outputs("./s21_grep -ivc 2 1.txt", "grep -ivc 2 1.txt");

  printf("27 ");
  // Тест 27: Шаблон из нескольких слов
  compare_outputs("./s21_grep -e 'hello.*world' 1.txt",
                  "grep -e 'hello.*world' 1.txt");

  printf("28 ");
  // Тест 28: Несколько шаблонов (-e)
  compare_outputs("./s21_grep -e 2 -e 3 1.txt", "grep -e 2 -e 3 1.txt");

  printf("29 ");
  // Тест 29: -l с несколькими файлами и отсутствием совпадений
  compare_outputs("./s21_grep -l not_found 1.txt 2.txt",
                  "grep -l not_found 1.txt 2.txt");

  printf("30 ");
  // Тест 30: Обработка очень длинных строк
  compare_outputs("./s21_grep -e vvvvvvvvvvvvvvvvvvvvvvvvvvv long_files.txt",
                  "grep -e vvvvvvvvvvvvvvvvvvvvvvvvvvv long_files.txt");

  printf("31 ");
  // Тест 31: -s (подавление ошибок)
  compare_outputs("./s21_grep -s 2 nonexistent.txt",
                  "grep -s 2 nonexistent.txt");

  printf("32 ");
  // Тест 32: Комбинация -n и -h
  compare_outputs("./s21_grep -nh 2 1.txt 2.txt", "grep -nh 2 1.txt 2.txt");

  // printf("33 ");
  // // Тест 33: Вывод всех строк (-v с пустым шаблоном)
  // compare_outputs("./s21_grep -v -e '' 1.txt", "grep -v -e '' 1.txt");

  printf("34 ");
  // Тест 34: -o с несколькими совпадениями в одной строке
  compare_outputs("./s21_grep -o 'word' 1.txt", "grep -o 'word' 1.txt");

  return 0;
}
