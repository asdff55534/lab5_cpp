
#include "lab5.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

int main() {
  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  int choice;

  do {
    std::cout << "\n===== ЛАБОРАТОРНАЯ РАБОТА №5 =====\n";
    std::cout << "Вариант 9\n";
    std::cout << "1. Бинарный файл\n";
    std::cout << "2. Матрица из бинарного файла\n";
    std::cout << "3. Информация об игрушках\n";
    std::cout << "4. Сумма максимального и минимального\n";
    std::cout << "5. Сумма четных элементов\n";
    std::cout << "6. Первые символы строк\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите задание: ";

    std::cin >> choice;

    switch (choice) {
      case 1: {
        int k;

        std::cout << "Введите k: ";
        std::cin >> k;

        Lab5::fill_binary_file("numbers.dat");

        std::cout << "\nИсходный файл:\n";
        Lab5::show_binary_file("numbers.dat");

        Lab5::task_1("numbers.dat", "result1.dat", k);

        std::cout << "Результирующий файл:\n";
        Lab5::show_binary_file("result1.dat");
        break;
      }

      case 2: {
        int n;

        std::cout << "Введите размер матрицы: ";
        std::cin >> n;

        Lab5::fill_binary_file("numbers.dat");

        std::cout << "Числа исходного файла:\n";
        Lab5::show_binary_file("numbers.dat");

        Lab5::task_2("numbers.dat", n);
        break;
      }

      case 3:
        Lab5::fill_toys_file("toys.dat");
        Lab5::task_3("toys.dat");
        break;

      case 4:
        Lab5::fill_text_file("numbers_lines.txt");
        Lab5::task_4("numbers_lines.txt");
        break;

      case 5:
        Lab5::fill_numbers_file("numbers_many.txt");
        Lab5::task_5("numbers_many.txt");
        break;

      case 6:
        Lab5::fill_lines_file("text.txt");
        Lab5::task_6("text.txt", "result6.txt");
        break;

      case 0:
        std::cout << "Программа завершена.\n";
        break;

      default:
        std::cout << "Неверный номер задания.\n";
    }

  } while (choice != 0);

  return 0;
}
