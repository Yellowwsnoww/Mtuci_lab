#include <iostream>
#include <iomanip>
#include <cmath>

namespace {
    const double TOLERANCE = 1e-6;
    const double RANGE_START = 0.0;
    const double RANGE_END = 1.0;
    const double STEP_H = 0.2;

    const int MULT_FIVE = 5;
    const int EVEN_START = 2;
    const int EVEN_END = 8;
    const int EVEN_STEP = 2;
    const int TRIPLE_START = 3;
    const int TRIPLE_END = 9;
    const int TRIPLE_STEP = 3;
    const int OFFSET_TWO = 2;

    const int W_X = 8;
    const int W_FUNC = 16;
    const int W_CNT = 6;
    const int PREC_X = 2;
    const int PREC_VAL = 7;

    const int SUM_3 = 3;
    const int SUM_5 = 5;
    const int SUM_10 = 10;

    void runTask1() {
        int n = 0;
        int m = 0;
        std::cout << "\n[Задача 1] Введите n и m (m < n): ";
        if (!(std::cin >> n >> m) || n < 1 || m < 1 || m >= n) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Ошибка: проверьте условие 1 <= m < n.\n";
            return;
        }

        double total = 0.0;
        for (int k = 1; k <= n; ++k) {
            if (k % MULT_FIVE == 0 && k % m != 0) {
                total += static_cast<double>(k);
            }
        }
        std::cout << std::fixed << std::setprecision(0);
        std::cout << "Итоговая сумма: " << total << "\n";
    }

    void runTask2() {
        double a = 0.0;
        std::cout << "\n[Задача 2] Введите вещественное a: ";
        if (!(std::cin >> a)) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Ошибка ввода значения a.\n";
            return;
        }

        double res = 1.0;
        if (a >= 0.0) {
            for (int i = EVEN_START; i <= EVEN_END; i += EVEN_STEP) {
                res *= static_cast<double>(i * i);
            }
            res -= a;
        } else {
            for (int i = TRIPLE_START; i <= TRIPLE_END; i += TRIPLE_STEP) {
                res *= static_cast<double>(i - OFFSET_TWO);
            }
        }
        std::cout << std::fixed << std::setprecision(PREC_VAL);
        std::cout << "Значение S = " << res << "\n";
    }

    void runTask3() {
        std::cout << "\n[Задача 3 - Вариант 13] Y(x) = ln((1+x)/(1-x)), 0 <= x < 1\n";
        std::cout << std::left
                  << std::setw(W_X) << "x"
                  << std::setw(W_FUNC) << "Y(x)"
                  << std::setw(W_FUNC) << "S(x)"
                  << std::setw(W_CNT) << "N" << "\n";

        for (double x = RANGE_START; x < RANGE_END - 1e-9; x += STEP_H) {
            const double exact = std::log((1.0 + x) / (1.0 - x));

            double currentTerm = 2.0 * x;
            double seriesSum = currentTerm;
            int n = 0;

            while (std::fabs(currentTerm) >= TOLERANCE) {
                ++n;
                const double coeff = (static_cast<double>(2 * n - 1) * x * x) / static_cast<double>(2 * n + 1);
                currentTerm *= coeff;
                seriesSum += currentTerm;
            }

            std::cout << std::left << std::fixed
                      << std::setw(W_X) << std::setprecision(PREC_X) << x
                      << std::setw(W_FUNC) << std::setprecision(PREC_VAL) << exact
                      << std::setw(W_FUNC) << std::setprecision(PREC_VAL) << seriesSum
                      << std::setw(W_CNT) << n << "\n";
        }
    }

    void runTask4() {
        std::cout << "\n[Задача 4 - Вариант 13] Ряд с x^(n+1) / (n * 2^n)\n";
        double x = 0.0;
        std::cout << "Введите вещественное x: ";
        if (!(std::cin >> x)) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Ошибка ввода x.\n";
            return;
        }

        char again = 'y';
        while (again == 'y' || again == 'Y') {
            int n = 0;
            std::cout << "Введите натуральное n: ";
            if (!(std::cin >> n) || n < 1) {
                std::cin.clear();
                std::cin.ignore(1024, '\n');
                std::cout << "Ошибка: n должно быть натуральным.\n";
                continue;
            }

            double y = x;
            double term = (x * x) / 2.0;
            y += term;

            std::cout << std::fixed << std::setprecision(PREC_VAL);
            if (n + 1 == SUM_3 && 2 == SUM_3) {
                std::cout << "Сумма 3 слагаемых: " << y << "\n";
            }

            for (int k = 2; k <= n; ++k) {
                const double ratio = (x * static_cast<double>(k - 1)) / (2.0 * static_cast<double>(k));
                term *= ratio;
                y += term;

                const int termsCount = k + 1;
                if (termsCount == SUM_3) {
                    std::cout << "Промежуточная сумма (3 слагаемых):  " << y << "\n";
                } else if (termsCount == SUM_5) {
                    std::cout << "Промежуточная сумма (5 слагаемых):  " << y << "\n";
                } else if (termsCount == SUM_10) {
                    std::cout << "Промежуточная сумма (10 слагаемых): " << y << "\n";
                }
            }

            std::cout << "Результат y при n = " << n << ": " << y << "\n";
            std::cout << "Посчитать для другого n? (y/n): ";
            std::cin >> again;
        }
    }
}

int main() {
    char answer = 'y';
    while (answer == 'y' || answer == 'Y') {
        int part = 0;
        std::cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА №2 (Вариант 13) ===\n";
        std::cout << "1. Сумма чисел (кратных 5, не кратных m)\n";
        std::cout << "2. Вычисление произведения S\n";
        std::cout << "3. Таблица ряда Тейлора для ln((1+x)/(1-x))\n";
        std::cout << "4. Частичные и полная суммы ряда\n";
        std::cout << "Выберите задание (1-4): ";

        if (!(std::cin >> part)) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "Ошибка выбора.\n";
        } else {
            switch (part) {
                case 1: runTask1(); break;
                case 2: runTask2(); break;
                case 3: runTask3(); break;
                case 4: runTask4(); break;
                default: std::cout << "Нет такого пункта.\n"; break;
            }
        }

        std::cout << "\nПродолжить работу? (y/n): ";
        std::cin >> answer;
    }
    return 0;
}
