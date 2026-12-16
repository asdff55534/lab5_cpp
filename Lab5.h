
#ifndef LAB5_LAB5_H_
#define LAB5_LAB5_H_

#include <string>

class Lab5 {
public:
    struct Toy {
        char name[50];
        double price;
        int min_age;
        int max_age;
    };

    static void fill_binary_file(const std::string& filename);
    static void show_binary_file(const std::string& filename);
    static void task_1(const std::string& source,
                       const std::string& result, int k);

    static void task_2(const std::string& filename, int n);

    static void fill_toys_file(const std::string& filename);
    static void task_3(const std::string& filename);

    static void fill_text_file(const std::string& filename);
    static void task_4(const std::string& filename);

    static void fill_numbers_file(const std::string& filename);
    static void task_5(const std::string& filename);

    static void fill_lines_file(const std::string& filename);
    static void task_6(const std::string& source,
                       const std::string& result);
};

#endif
