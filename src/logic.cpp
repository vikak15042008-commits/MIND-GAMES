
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

// Испытание «Логика»
int playLogic()
{
    std::cout << "\n====================================\n";
    std::cout << "                ЛОГИКА\n";
    std::cout << "====================================\n";

    std::cout << "Найдите следующее число в каждой последовательности.\n";
    std::cout << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n";

    const int sequences[5][4] =
    {
        {2, 4, 6, 8},
        {3, 6, 12, 24},
        {5, 10, 15, 20},
        {1, 4, 9, 16},
        {2, 5, 10, 17}
    };

    const int answers[5] =
    {
        10, 48, 25, 25, 26
    };

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::cout << "\nРаунд " << round + 1 << " из 5\n";

        std::cout << "Последовательность: ";

        for (int i = 0; i < 4; ++i)
        {
            std::cout << sequences[round][i] << " ";
        }

        std::cout << "?\n";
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

    std::cout << "\nИспытание «ЛОГИКА» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
