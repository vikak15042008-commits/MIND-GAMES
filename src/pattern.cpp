
#include "../include/game.h"

#include <string>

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

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::cout << "\nРаунд " << round + 1 << " из 5\n";
        std::cout << "Последовательность: "
                  << patterns[round] << '\n';

        std::cout << "Введите пропущенный символ: ";

        std::string answer;
        std::cin >> answer;

        if (answer.size() == 1 && answer[0] == answers[round])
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

    std::cout << "\nИспытание «ЗАКОНОМЕРНОСТИ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
