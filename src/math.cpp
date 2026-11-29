
#include "../include/game.h"

#include <limits>

// Вспомогательная функция для чтения числа
namespace
{
    int readNumber()
    {
        int number;

        while (!(std::cin >> number))
        {
            std::cout << "Введите корректное число: ";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
        }

        return number;
    }
}

// Испытание «Математика»
int playMath()
{
    std::cout << "\n====================================\n";
    std::cout << "             МАТЕМАТИКА\n";
    std::cout << "====================================\n";

    std::cout << "Решите математические примеры.\n";
    std::cout << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n";

    const int firstNumbers[5] = {15, 8, 72, 144, 25};
    const int secondNumbers[5] = {27, 7, 9, 12, 16};

    const char operations[5] = {'+', '*', '/', '/', '*'};
    const int answers[5] = {42, 56, 8, 12, 400};

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::cout << "\nРаунд " << round + 1 << " из 5\n";

        std::cout << firstNumbers[round] << " "
                  << operations[round] << " "
                  << secondNumbers[round] << " = ?\n";

        std::cout << "Ваш ответ: ";

        int answer = readNumber();

        if (answer == answers[round])
        {
            std::cout << "Правильно! +20 баллов\n";
            score += 20;
        }
        else
        {
            std::cout << "Неправильно. +0 баллов\n";
            std::cout << "Правильный ответ: " << answers[round] << '\n';
        }

        std::cout << "Текущий результат: " << score << "/100 баллов\n";
    }

    std::cout << "\nИспытание «МАТЕМАТИКА» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
