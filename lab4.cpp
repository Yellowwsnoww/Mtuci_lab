#include <iostream>
#include <iomanip>
#include <random>
#include <clocale>

namespace {
    const size_t STAT_LEN = 7;
    const size_t DYN_MIN = 1;
    const size_t DYN_MAX = 100000;

    const int RAND_LOW = 0;
    const int RAND_HIGH = 99;

    const size_t IDX_ZERO = 0;
    const size_t STEP_ONE = 1;

    const int W_ALGO = 22;
    const int W_RUN = 26;
    const int W_STAT = 15;
    const int LINE_LEN = 78;

    struct Metrics {
        size_t cmpCount;
        size_t swapCount;
    };

    void generateData(int* data, const size_t len, std::default_random_engine& gen, std::uniform_int_distribution<int>& distr) {
        if (data == nullptr || len == IDX_ZERO) {
            return;
        }
        for (size_t i = IDX_ZERO; i < len; ++i) {
            data[i] = distr(gen);
        }
    }

    void duplicateData(const int* src, int* dst, const size_t len) {
        if (src == nullptr || dst == nullptr || len == IDX_ZERO) {
            return;
        }
        for (size_t i = IDX_ZERO; i < len; ++i) {
            dst[i] = src[i];
        }
    }

    void showArray(const int* data, const size_t len) {
        if (data == nullptr || len == IDX_ZERO) {
            return;
        }
        for (size_t i = IDX_ZERO; i < len; ++i) {
            std::cout << data[i] << (i + STEP_ONE < len ? " " : "");
        }
        std::cout << std::endl;
    }

    void exchange(int& x, int& y) {
        const int buffer = x;
        x = y;
        y = buffer;
    }

    Metrics sortBySelection(int* data, const size_t len, const bool isAsc) {
        Metrics res = { IDX_ZERO, IDX_ZERO };
        if (data == nullptr || len <= STEP_ONE) {
            return res;
        }
        for (size_t i = IDX_ZERO; i < len - STEP_ONE; ++i) {
            size_t extremeIdx = i;
            for (size_t j = i + STEP_ONE; j < len; ++j) {
                ++res.cmpCount;
                const bool needUpdate = isAsc ? (data[j] < data[extremeIdx]) : (data[j] > data[extremeIdx]);
                if (needUpdate) {
                    extremeIdx = j;
                }
            }
            if (extremeIdx != i) {
                exchange(data[i], data[extremeIdx]);
                ++res.swapCount;
            }
        }
        return res;
    }

    Metrics sortByBubble(int* data, const size_t len, const bool isAsc) {
        Metrics res = { IDX_ZERO, IDX_ZERO };
        if (data == nullptr || len <= STEP_ONE) {
            return res;
        }
        for (size_t i = IDX_ZERO; i < len - STEP_ONE; ++i) {
            bool hasSwaps = false;
            for (size_t j = IDX_ZERO; j < len - STEP_ONE - i; ++j) {
                ++res.cmpCount;
                const bool needSwap = isAsc ? (data[j] > data[j + STEP_ONE]) : (data[j] < data[j + STEP_ONE]);
                if (needSwap) {
                    exchange(data[j], data[j + STEP_ONE]);
                    ++res.swapCount;
                    hasSwaps = true;
                }
            }
            if (!hasSwaps) {
                break;
            }
        }
        return res;
    }

    void drawDivider() {
        for (int i = 0; i < LINE_LEN; ++i) {
            std::cout << "=";
        }
        std::cout << std::endl;
    }

    void drawHeader() {
        drawDivider();
        std::cout << std::left
                  << std::setw(W_ALGO) << "Метод сортировки"
                  << std::setw(W_RUN) << "Этап тестирования"
                  << std::setw(W_STAT) << "Сравнений"
                  << std::setw(W_STAT) << "Обменов" << std::endl;
        drawDivider();
    }

    void drawRow(const char* algo, const char* stage, const Metrics m) {
        std::cout << std::left
                  << std::setw(W_ALGO) << algo
                  << std::setw(W_RUN) << stage
                  << std::setw(W_STAT) << m.cmpCount
                  << std::setw(W_STAT) << m.swapCount << std::endl;
    }
}

int main() {
    std::setlocale(LC_ALL, "Russian");

    std::random_device dev{};
    std::default_random_engine gen(dev());
    std::uniform_int_distribution<int> distr(RAND_LOW, RAND_HIGH);

    int origArr[STAT_LEN];
    int arrSel[STAT_LEN];
    int arrBub[STAT_LEN];

    generateData(origArr, STAT_LEN, gen, distr);
    duplicateData(origArr, arrSel, STAT_LEN);
    duplicateData(origArr, arrBub, STAT_LEN);

    std::cout << "СТАТИЧЕСКИЙ МАССИВ (" << STAT_LEN << " элементов)" << std::endl;
    std::cout << "Начальные данные: ";
    showArray(origArr, STAT_LEN);

    const Metrics s1 = sortBySelection(arrSel, STAT_LEN, true);
    const Metrics b1 = sortByBubble(arrBub, STAT_LEN, true);
    std::cout << "Прогон 1 (по возрастанию): ";
    showArray(arrSel, STAT_LEN);

    const Metrics s2 = sortBySelection(arrSel, STAT_LEN, true);
    const Metrics b2 = sortByBubble(arrBub, STAT_LEN, true);
    std::cout << "Прогон 2 (повторно возр.): ";
    showArray(arrSel, STAT_LEN);

    const Metrics s3 = sortBySelection(arrSel, STAT_LEN, false);
    const Metrics b3 = sortByBubble(arrBub, STAT_LEN, false);
    std::cout << "Прогон 3 (по убыванию):    ";
    showArray(arrSel, STAT_LEN);

    drawHeader();
    drawRow("Выбором", "1. По возрастанию", s1);
    drawRow("Пузырьком", "1. По возрастанию", b1);
    drawRow("Выбором", "2. Повторно по возр.", s2);
    drawRow("Пузырьком", "2. Повторно по возр.", b2);
    drawRow("Выбором", "3. По убыванию", s3);
    drawRow("Пузырьком", "3. По убыванию", b3);
    drawDivider();

    std::cout << "\nДИНАМИЧЕСКИЙ МАССИВ" << std::endl;
    std::cout << "Задайте размер массива (" << DYN_MIN << ".." << DYN_MAX << "): ";
    size_t n = IDX_ZERO;
    if (!(std::cin >> n) || n < DYN_MIN || n > DYN_MAX) {
        std::cout << "Некорректный размер массива." << std::endl;
        return 0;
    }

    int* dynOrig = new int[n];
    int* dynSel = new int[n];
    int* dynBub = new int[n];

    generateData(dynOrig, n, gen, distr);
    duplicateData(dynOrig, dynSel, n);
    duplicateData(dynOrig, dynBub, n);

    const Metrics ds = sortBySelection(dynSel, n, true);
    const Metrics db = sortByBubble(dynBub, n, true);

    drawHeader();
    drawRow("Выбором", "Динамический массив", ds);
    drawRow("Пузырьком", "Динамический массив", db);
    drawDivider();

    delete[] dynOrig;
    delete[] dynSel;
    delete[] dynBub;
    dynOrig = nullptr;
    dynSel = nullptr;
    dynBub = nullptr;

    return 0;
}
