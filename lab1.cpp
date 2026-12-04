#include <iostream>
#include <clocale>

namespace {
    const int MIN_H = 0;
    const int MAX_H = 23;
    const int MIN_M = 0;
    const int MAX_M = 59;

    const int ZERO_VAL = 0;
    const int HALF_DAY = 12;
    const int TEN_LIMIT = 10;

    const int MORNING_BEGIN = 5;
    const int DAY_BEGIN = 12;
    const int EVENING_BEGIN = 18;

    const int MOD_10 = 10;
    const int MOD_100 = 100;
    const int TEEN_LOW = 11;
    const int TEEN_HIGH = 14;
    const int REM_ONE = 1;
    const int REM_TWO = 2;
    const int REM_FOUR = 4;

    enum class PartOfDay {
        NIGHT_TIME,
        MORNING_TIME,
        DAY_TIME,
        EVENING_TIME
    };

    void outputPadded(const int num) {
        if (num < TEN_LIMIT) {
            std::cout << ZERO_VAL;
        }
        std::cout << num;
    }

    void outputHourWord(const int hour12) {
        const int lastTwo = hour12 % MOD_100;
        const int lastOne = hour12 % MOD_10;

        if (lastTwo >= TEEN_LOW && lastTwo <= TEEN_HIGH) {
            std::cout << " часов";
        } else if (lastOne == REM_ONE) {
            std::cout << " час";
        } else if (lastOne >= REM_TWO && lastOne <= REM_FOUR) {
            std::cout << " часа";
        } else {
            std::cout << " часов";
        }
    }

    void outputMinuteWord(const int min) {
        const int lastTwo = min % MOD_100;
        const int lastOne = min % MOD_10;

        if (lastTwo >= TEEN_LOW && lastTwo <= TEEN_HIGH) {
            std::cout << " минут";
        } else if (lastOne == REM_ONE) {
            std::cout << " минута";
        } else if (lastOne >= REM_TWO && lastOne <= REM_FOUR) {
            std::cout << " минуты";
        } else {
            std::cout << " минут";
        }
    }

    PartOfDay resolvePart(const int h24) {
        if (h24 >= MORNING_BEGIN && h24 < DAY_BEGIN) {
            return PartOfDay::MORNING_TIME;
        }
        if (h24 >= DAY_BEGIN && h24 < EVENING_BEGIN) {
            return PartOfDay::DAY_TIME;
        }
        if (h24 >= EVENING_BEGIN) {
            return PartOfDay::EVENING_TIME;
        }
        return PartOfDay::NIGHT_TIME;
    }

    void outputPartWord(const PartOfDay part) {
        switch (part) {
            case PartOfDay::MORNING_TIME:
                std::cout << "утра";
                break;
            case PartOfDay::DAY_TIME:
                std::cout << "дня";
                break;
            case PartOfDay::EVENING_TIME:
                std::cout << "вечера";
                break;
            case PartOfDay::NIGHT_TIME:
                std::cout << "ночи";
                break;
        }
    }
}

int main() {
    std::setlocale(LC_ALL, "Russian");

    int h = 0;
    int m = 0;

    if (!(std::cin >> h >> m) || h < MIN_H || h > MAX_H || m < MIN_M || m > MAX_M) {
        std::cout << "введены недопустимые данные;" << std::endl;
        return 0;
    }

    outputPadded(h);
    std::cout << " ";
    outputPadded(m);
    std::cout << " - ";

    if (h == ZERO_VAL && m == ZERO_VAL) {
        std::cout << "полночь;" << std::endl;
        return 0;
    }

    if (h == HALF_DAY && m == ZERO_VAL) {
        std::cout << "полдень;" << std::endl;
        return 0;
    }

    const PartOfDay currentPart = resolvePart(h);
    int h12 = h;
    if (h == ZERO_VAL) {
        h12 = HALF_DAY;
    } else if (h > HALF_DAY) {
        h12 = h - HALF_DAY;
    }

    std::cout << h12;
    outputHourWord(h12);

    if (m == ZERO_VAL) {
        std::cout << " ";
        outputPartWord(currentPart);
        std::cout << " ровно;" << std::endl;
    } else {
        std::cout << " " << m;
        outputMinuteWord(m);
        std::cout << " ";
        outputPartWord(currentPart);
        std::cout << ";" << std::endl;
    }

    return 0;
}
