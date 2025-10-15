// Lab_04_4.cpp
// < Верхоляк Дмитро Юрійович >
// Лабораторна робота № 4.4
// Табуляція функції, заданої графіком.
// Варіант 2

#include <iostream>
#include <iomanip>
#include <cmath>

int main() {
    double x_start, x_end, dx, R;

    std::cout << "x_start = "; std::cin >> x_start;
    do {
        std::cout << "x_end = "; std::cin >> x_end;
    } while (x_end < x_start);

    do {
        std::cout << "dx = "; std::cin >> dx;
    } while (dx <= 0.0);

    std::cout << "R = "; std::cin >> R;

    // Перевірка R: R має бути > 0 і R < 8, щоб графік мав сенс.
    if (R <= 0 || R >= 8) {
        std::cout << "Помилка: R має бути 0 < R < 8 для коректної побудови лінійних ділянок." << std::endl;
        return 1;
    }

    // Шапка таблиці
    std::cout << "--------------------------" << std::endl;
    std::cout << "|"
        << std::setw(8) << "x"
        << std::setw(2) << "|"
        << std::setw(8) << "y"
        << std::setw(2) << "|" << std::endl;
    std::cout << "--------------------------" << std::endl;

    for (double x = x_start; x <= x_end; x += dx) {
        double y = 0.0;
        bool error_flag = false;

        // 1. x <= -8 (Горизонтальна лінія y = -1)
        if (x <= -8.0) {
            y = -1.0;
        }
        // 2. -8 < x <= -R (Пряма лінія)
        else if (x <= -R) {
            // y = (1/(8 - R)) * (x + 8) - 1
            y = (1.0 / (8.0 - R)) * (x + 8.0) - 1.0;
        }
        // 3. -R < x <= R (Нижнє півколо y = -sqrt(R^2 - x^2))
        else if (x <= R) {
            double arg = R * R - x * x;
            if (arg < 0) { // На випадок похибок округлення біля R
                error_flag = true;
            }
            else {
                y = -std::sqrt(arg);
            }
        }
        // 4. R < x <= 5 (Пряма лінія)
        else if (x <= 5.0) {
            // y = ((2 + R) / (5 - R)) * (x - 5) + 2
            y = ((2.0 + R) / (5.0 - R)) * (x - 5.0) + 2.0;
        }
        // 5. x > 5 (Горизонтальна лінія y = 3)
        else {
            y = 3.0;
        }

        // Виведення результатів
        std::cout << std::fixed << std::setprecision(4) << "|"
            << std::setw(8) << x
            << std::setw(2) << "|";

        if (error_flag) {
            std::cout << std::setw(8) << "NAN" << std::setw(2) << "|" << std::endl;
        }
        else {
            std::cout << std::setw(8) << y
                << std::setw(2) << "|" << std::endl;
        }
    }

    std::cout << "--------------------------" << std::endl;
    return 0;
}