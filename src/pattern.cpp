
#include "../include/game.h"

#include <algorithm>
#include <array>
#include <numeric>
#include <random>

// Испытание «Закономерности»
int playPattern()
{
    std::cout << "\n====================================\n";
    std::cout << "          ЗАКОНОМЕРНОСТИ\n";
    std::cout << "====================================\n";

    std::cout << "Найдите пропущенный символ в каждой последовательности.\n";
    std::cout << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n";

    const std::string patterns[5] =
    {
        "A B A B A ?",
        "X Y Z X Y ?",
        "1 2 3 1 2 ?",
        "* # * # * ?",
        "A C E G ?"
    };

    const char answers[5] =
    {
        'B', 'Z', '3', '#', 'I'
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
        std::cout << "Последовательность: "
                  << patterns[task] << '\n';

        std::string answer;

        if (!readLineWithTimeout(answer, 10))
        {
            std::cout << "Раунд пропущен. +0 баллов\n";
            std::cout << "Правильный ответ: "
                      << answers[task] << '\n';
        }
        else if (answer.size() == 1 && answer[0] == answers[task])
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

        std::cout << "Текущий результат: "
                  << score << "/100 баллов\n";
    }

    std::cout << "\nИспытание «ЗАКОНОМЕРНОСТИ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
