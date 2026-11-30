
#include "../include/game.h"

#include <algorithm>
#include <array>
#include <numeric>
#include <random>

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
        std::cout << "Последовательность: ";

        for (int i = 0; i < 4; ++i)
        {
            std::cout << sequences[task][i] << " ";
        }

        std::cout << "?\n";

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

    std::cout << "\nИспытание «ЛОГИКА» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
