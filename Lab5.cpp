#include "lab5.h"

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

void Lab5::fill_binary_file(const std::string& filename) {
  std::ofstream file(filename, std::ios::binary);

  if (!file) {
    std::cout << "Не удалось создать файл.\n";
    return;
  }

  for (int i = 0; i < 20; ++i) {
    int number = std::rand() % 101 - 50;
    file.write(reinterpret_cast<const char*>(&number), sizeof(number));
  }
}

void Lab5::show_binary_file(const std::string& filename) {
  std::ifstream file(filename, std::ios::binary);

  if (!file) {
    std::cout << "Ошибка открытия файла.\n";
    return;
  }

  int number;

  while (file.read(reinterpret_cast<char*>(&number), sizeof(number))) {
    std::cout << number << ' ';
  }

  std::cout << '\n';
}

void Lab5::task_1(const std::string& source,
                  const std::string& result, int k) {
  if (k == 0) {
    std::cout << "Число k не должно быть равно нулю.\n";
    return;
  }

  std::ifstream input(source, std::ios::binary);
  std::ofstream output(result, std::ios::binary);

  if (!input || !output) {
    std::cout << "Ошибка открытия файла.\n";
    return;
  }

  int number;

  while (input.read(reinterpret_cast<char*>(&number), sizeof(number))) {
    if (number % k != 0) {
      output.write(reinterpret_cast<const char*>(&number), sizeof(number));
    }
  }

  std::cout << "Новый файл создан: " << result << '\n';
}

void Lab5::task_2(const std::string& filename, int n) {
  if (n <= 0) {
    std::cout << "Размер матрицы должен быть положительным.\n";
    return;
  }

  std::ifstream file(filename, std::ios::binary);

  if (!file) {
    std::cout << "Ошибка открытия файла.\n";
    return;
  }

  std::vector<std::vector<int>> matrix(
      n, std::vector<int>(n, 0));

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      int number;

      if (file.read(reinterpret_cast<char*>(&number), sizeof(number))) {
        matrix[i][j] = number;
      }
    }
  }

  int best_column = 0;
  long double max_product = -1;

  for (int j = 0; j < n; ++j) {
    long double product = 1;

    for (int i = 0; i < n; ++i) {
      product *= matrix[i][j];
    }

    if (std::fabs(product) > max_product) {
      max_product = std::fabs(product);
      best_column = j;
    }
  }

  std::cout << "Матрица:\n";

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      std::cout << matrix[i][j] << '\t';
    }

    std::cout << '\n';
  }

  std::cout << "Номер столбца: " << best_column + 1 << '\n';
  std::cout << "Модуль произведения: " << max_product << '\n';
}

void Lab5::fill_toys_file(const std::string& filename) {
  std::ofstream file(filename, std::ios::binary);

  if (!file) {
    std::cout << "Не удалось создать файл.\n";
    return;
  }

  Toy toys[] = {
      {"Мяч", 300, 2, 5},
      {"Кукла", 700, 3, 8},
      {"Машинка", 450, 2, 6},
      {"Конструктор", 1200, 5, 12},
      {"Погремушка", 250, 0, 2}
  };

  for (const Toy& toy : toys) {
    file.write(reinterpret_cast<const char*>(&toy), sizeof(toy));
  }
}

void Lab5::task_3(const std::string& filename) {
  std::ifstream file(filename, std::ios::binary);

  if (!file) {
    std::cout << "Ошибка открытия файла.\n";
    return;
  }

  Toy toy;
  bool found = false;

  std::cout << "Список игрушек:\n";

  while (file.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    std::cout << toy.name << ", цена: " << toy.price
              << ", возраст: " << toy.min_age
              << "-" << toy.max_age << '\n';

    if (std::strcmp(toy.name, "Мяч") != 0 &&
        toy.min_age <= 3 && toy.max_age >= 3) {
      found = true;
    }
  }

  if (found) {
    std::cout << "Для трехлетнего ребенка есть подходящая игрушка, "
              << "кроме мяча.\n";
  } else {
    std::cout << "Подходящую игрушку найти нельзя.\n";
  }
}

void Lab5::fill_text_file(const std::string& filename) {
  std::ofstream file(filename);

  if (!file) {
    std::cout << "Не удалось создать файл.\n";
    return;
  }

  for (int i = 0; i < 15; ++i) {
    file << std::rand() % 101 - 50 << '\n';
  }
}

void Lab5::task_4(const std::string& filename) {
  std::ifstream file(filename);

  if (!file) {
    std::cout << "Ошибка открытия файла.\n";
    return;
  }

  int number;
  int min_number = std::numeric_limits<int>::max();
  int max_number = std::numeric_limits<int>::min();
  bool has_numbers = false;

  std::cout << "Числа в файле:\n";

  while (file >> number) {
    std::cout << number << ' ';

    if (number < min_number) {
      min_number = number;
    }

    if (number > max_number) {
      max_number = number;
    }

    has_numbers = true;
  }

  std::cout << '\n';

  if (!has_numbers) {
    std::cout << "Файл пуст.\n";
    return;
  }

  std::cout << "Минимальное число: " << min_number << '\n';
  std::cout << "Максимальное число: " << max_number << '\n';
  std::cout << "Их сумма: " << min_number + max_number << '\n';
}

void Lab5::fill_numbers_file(const std::string& filename) {
  std::ofstream file(filename);

  if (!file) {
    std::cout << "Не удалось создать файл.\n";
    return;
  }

  for (int i = 0; i < 20; ++i) {
    file << std::rand() % 101 - 50 << ' ';

    if ((i + 1) % 5 == 0) {
      file << '\n';
    }
  }
}

void Lab5::task_5(const std::string& filename) {
  std::ifstream file(filename);

  if (!file) {
    std::cout << "Ошибка открытия файла.\n";
    return;
  }

  int number;
  int sum = 0;

  std::cout << "Числа в файле:\n";

  while (file >> number) {
    std::cout << number << ' ';

    if (number % 2 == 0) {
      sum += number;
    }
  }

  std::cout << "\nСумма четных элементов: " << sum << '\n';
}

void Lab5::fill_lines_file(const std::string& filename) {
  std::ofstream file(filename);

  if (!file) {
    std::cout << "Не удалось создать файл.\n";
    return;
  }

  file << "Мама\n";
  file << "Папа\n";
  file << "Кошка\n";
  file << "Дом\n";
}

void Lab5::task_6(const std::string& source,
                  const std::string& result) {
  std::ifstream input(source);
  std::ofstream output(result);

  if (!input || !output) {
    std::cout << "Ошибка открытия файла.\n";
    return;
  }

  std::string line;

  std::cout << "Исходные строки:\n";

  while (std::getline(input, line)) {
    std::cout << line << '\n';

    if (!line.empty()) {
      unsigned char first = line[0];
      int length = 1;

      if ((first & 0x80) == 0) {
        length = 1;
      } else if ((first & 0xE0) == 0xC0) {
        length = 2;
      } else if ((first & 0xF0) == 0xE0) {
        length = 3;
      } else {
        length = 4;
      }

      output << line.substr(0, length) << '\n';
    } else {
      output << '\n';
    }
  }

  std::cout << "Первые символы записаны в файл: "
            << result << '\n';
}