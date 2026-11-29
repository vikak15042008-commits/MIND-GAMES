
#include "../include/game.h"

#include <limits>
#include <string>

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

// Испытание «Внимание»
int playAttention()
{
    std::cout << "\n====================================\n";
    std::cout << "              ВНИМАНИЕ\n";
    std::cout << "====================================\n";

    std::cout << "Посчитайте, сколько раз встречается заданный символ.\n";
    std::cout << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n";

    const std::string sequences[5] =
    {
        "ABACADAEAF",
        "XXYXXZXYXX",
        "MNMOMPMQMM",
        "1234512345",
        "QWERTYQWERTY"
    };

    const char targets[5] =
    {
        'A', 'X', 'M', '2', 'Q'
    };

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::cout << "\nРаунд " << round + 1 << " из 5\n";

        std::cout << "Последовательность: "
                  << sequences[round] << '\n';

        std::cout << "Сколько раз встречается символ '"
                  << targets[round] << "'?\n";

        int correctCount = 0;

        for (char symbol : sequences[round])
        {
            if (symbol == targets[round])
            {
                ++correctCount;
            }
        }

        std::cout << "Ваш ответ: ";
        int answer = readNumber();

        if (answer == correctCount)
        {
            std::cout << "Правильно! +20 баллов\n";
            score += 20;
        }
        else
        {
            std::cout << "Неправильно. +0 баллов\n";
            std::cout << "Правильный ответ: " << correctCount << '\n';
        }

        std::cout << "Текущий результат: " << score << "/100 баллов\n";
    }

    std::cout << "\nИспытание «ВНИМАНИЕ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
