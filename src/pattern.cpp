
#include "../include/game.h"

#include <iostream>
#include <string>
#include <random>
#include <cctype>
#include <chrono>
#include <algorithm>
#include <array>
#include <numeric>

// Испытание «Закономерности»
int playPattern()
{
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> typeDist(0, 3);
    std::uniform_int_distribution<int> letterDist(0, 25);
    std::uniform_int_distribution<int> stepDist(1, 3);
    std::uniform_int_distribution<int> symDist(0, 5);

    const std::string symbols = "*#@$&%";
    const int timeLimit = 10;

    std::cout << "\n========================================\n";
    std::cout << "                ЗАКОНОМЕРНОСТИ\n";
    std::cout << "========================================\n";
    std::cout << "Найдите пропущенный символ в каждом ряду.\n";
    std::cout << "Всего 5 раундов. На каждый ответ дается " << timeLimit << " секунд!(20 баллов за раунд)\n";

    // Создаём и перемешиваем порядок заданий
    std::array<int, 5> order;
    std::iota(order.begin(), order.end(), 0);

    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());

    std::shuffle(order.begin(), order.end(), generator);

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        int type = typeDist(gen);
        std::string pattern;

        if (type == 0)
        {
            char c1 = static_cast<char>('A' + letterDist(gen));
            char c2 = static_cast<char>('A' + letterDist(gen));
            char c3 = static_cast<char>('A' + letterDist(gen));
            if (c2 == c1)
            {
                c2 = (c1 == 'Z') ? 'A' : static_cast<char>(c1 + 1);
            }

            std::string trio;
            trio += c1;
            trio += c2;
            trio += c3;

            for (int i = 0; i < 7; ++i)
            {
                pattern += trio[i % 3];
            }
        }
        else if (type == 1)
        {
            char c1 = static_cast<char>('A' + letterDist(gen));
            char c2 = static_cast<char>('A' + letterDist(gen));
            char c3 = static_cast<char>('A' + letterDist(gen));
            char center = symbols[symDist(gen)];

            pattern += c1;
            pattern += c2;
            pattern += c3;
            pattern += center;
            pattern += c3;
            pattern += c2;
            pattern += c1;
        }
        else if (type == 2)
        {
            int step = stepDist(gen);
            std::uniform_int_distribution<int> safeStartDist(0, 25 - step * 5);
            char startChar = static_cast<char>('A' + safeStartDist(gen));

            for (int i = 0; i < 6; ++i)
            {
                pattern += static_cast<char>(startChar + i * step);
            }
        }
        else
        {
            char s1 = symbols[symDist(gen)];
            char s2 = static_cast<char>('A' + letterDist(gen));

            std::string block;
            block += s1;
            block += s2;
            block += s2;

            for (int i = 0; i < 7; ++i)
            {
                pattern += block[i % 3];
            }
        }

        std::uniform_int_distribution<int> missingDist(1, static_cast<int>(pattern.size()) - 1);
        int missingIndex = missingDist(gen);
        char correctAnswer = pattern[missingIndex];
        pattern[missingIndex] = '?';

        std::cout << "\nРаунд " << round + 1 << " из 5\n";
        std::cout << "Последовательность: ";
        for (size_t i = 0; i < pattern.size(); ++i)
        {
            std::cout << pattern[i];
            if (i + 1 < pattern.size())
            {
                std::cout << ' ';
            }
        }
        std::cout << '\n';

        std::cout << "Введите пропущенный символ(лимит " << timeLimit << "сек.): ";

        auto startTime = std::chrono::steady_clock::now();
        std::string answer;
        std::cin >> answer;
        auto endTime = std::chrono::steady_clock::now();

        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
        long long elapsedSec = elapsedMs / 1000;

        if (elapsedMs > timeLimit * 1000)
        {
            std::cout << "Время вышло! (" << elapsedSec << "сек.). +0 баллов\n";
            std::cout << "Правильный ответ: " << correctAnswer << '\n';
        }
        else if (answer.size() == 1 &&
                 static_cast<char>(std::toupper(static_cast<unsigned char>(answer.front()))) == correctAnswer)
        {
            std::cout << "Верно! (" << elapsedSec << "сек.) +20 баллов\n";
            score += 20;
        }
        else
        {
            std::cout << "Неверно. +0 баллов\n";
            std::cout << "Правильный ответ: " << correctAnswer << '\n';
        }

        std::cout << "Текущий результат: "
                  << score << "/100 баллов\n";
    }

    std::cout << "\nИспытание «ЗАКОНОМЕРНОСТИ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
