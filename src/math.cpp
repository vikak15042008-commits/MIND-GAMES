
#include "../include/game.h"

#include <algorithm>
#include <array>
#include <numeric>
#include <random>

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

    // Создаём и перемешиваем порядок заданий
    std::array<int, 5> order;
    std::iota(order.begin(), order.end(), 0);

    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());

    std::shuffle(order.begin(), order.end(), generator);

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        int task = order[round];

        std::cout << "\nРаунд " << round + 1 << " из 5\n";

        std::cout << firstNumbers[task] << " "
                  << operations[task] << " "
                  << secondNumbers[task] << " = ?\n";

        std::string input;

        if (!readLineWithTimeout(input, 10))
        {
            std::cout << "Раунд пропущен. +0 баллов\n";
            std::cout << "Правильный ответ: "
                      << answers[task] << '\n';
        }
        else
        {
            try
            {
                std::size_t position = 0;
                int answer = std::stoi(input, &position);

                if (position != input.size())
                {
                    std::cout << "Некорректный ответ. +0 баллов\n";
                    std::cout << "Правильный ответ: "
                              << answers[task] << '\n';
                }
                else if (answer == answers[task])
                {
                    std::cout << "Правильно! +20 баллов\n";
                    score += 20;
                }
                else
                {
                    std::cout << "Неправильно. +0 баллов\n";
                    std::cout << "Правильный ответ: "
                              << answers[task] << '\n';
                }
            }
            catch (...)
            {
                std::cout << "Некорректный ответ. +0 баллов\n";
                std::cout << "Правильный ответ: "
                          << answers[task] << '\n';
            }
        }

        std::cout << "Текущий результат: "
                  << score << "/100 баллов\n";
    }

    std::cout << "\nИспытание «МАТЕМАТИКА» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
