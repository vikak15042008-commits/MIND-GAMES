
#include "../include/game.h"

#include <string>
#include <array>
#include <algorithm>
#include <numeric>
#include <random>

// Испытание «Внимание»
int playAttention()
{
    std::cout << "\n====================================\n";
    std::cout << "              ВНИМАНИЕ\n";
    std::cout << "====================================\n";

    std::cout << "Посчитайте, сколько раз встречается заданный символ.\n";
    std::cout << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n";
    std::cout << "На каждый ответ даётся 10 секунд.\n";

    const std::array<std::string, 5> sequences =
    {
        "ABACADAEAF",
        "XXYXXZXYXX",
        "MNMOMPMQMM",
        "1234512345",
        "QWERTYQWERTY"
    };

    const std::array<char, 5> targets =
    {
        'A', 'X', 'M', '2', 'Q'
    };

    // Создаём и перемешиваем порядок заданий
    std::array<int, 5> order = {0, 1, 2, 3, 4};

    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(order.begin(), order.end(), gen);

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        int task = order[round];

        std::cout << "\nРаунд " << round + 1 << " из 5\n";

        std::cout << "Последовательность: "
                  << sequences[task] << '\n';

        std::cout << "Сколько раз встречается символ '"
                  << targets[task] << "'?\n";

        int correctCount = 0;

        for (char symbol : sequences[task])
        {
            if (symbol == targets[task])
            {
                ++correctCount;
            }
        }

        std::string input;

        if (!readLineWithTimeout(input, 10))
        {
            std::cout << "Правильный ответ: "
                      << correctCount << '\n';
            std::cout << "За раунд начислено 0 баллов.\n";
        }
        else
        {
            bool valid = !input.empty() && input.size() <= 2;

            for (char symbol : input)
            {
                if (symbol < '0' || symbol > '9')
                {
                    valid = false;
                    break;
                }
            }

            if (valid && std::stoi(input) == correctCount)
            {
                std::cout << "Правильно! +20 баллов\n";
                score += 20;
            }
            else
            {
                std::cout << "Неправильно. +0 баллов\n";
                std::cout << "Правильный ответ: "
                          << correctCount << '\n';
            }
        }

        std::cout << "Текущий результат: "
                  << score << "/100 баллов\n";
    }

    std::cout << "\nИспытание «ВНИМАНИЕ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
