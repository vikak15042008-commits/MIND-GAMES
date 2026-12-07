
#include "../include/console.h"
#include "../include/game.h"

#include <iostream>
#include <string>
#include <random>
#include <cctype>
#include <algorithm>
#include <array>
#include <numeric>

// Испытание «Закономерности»
int playPattern()
{
    Console::clearScreen();

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> typeDist(0, 3);
    std::uniform_int_distribution<int> letterDist(0, 25);
    std::uniform_int_distribution<int> stepDist(1, 3);
    std::uniform_int_distribution<int> symDist(0, 5);

    const std::string symbols = "*#@$&%";
    const int timeLimit = 15;

    std::cout << Console::purple << Console::bold;
    std::cout << "\n========================================\n";
    std::cout << "            ЗАКОНОМЕРНОСТИ\n";
    std::cout << "========================================\n";
    std::cout << Console::reset;

    std::cout << Console::white
              << "Найдите пропущенный символ, который должен стоять на месте [?].\n"
              << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n"
              << "На каждый ответ даётся " << timeLimit << " секунд.\n\n"
              << Console::reset;

    std::cout << Console::gray
              << "Esc — прервать испытание и вернуться в меню.\n"
              << Console::reset;
        std::cout << "\n" << Console::gold << Console::bold
              << "Нажмите Enter, чтобы начать испытание.\n"
              << Console::reset;

    InputStatus startStatus = waitForEnter();

    if (startStatus == InputStatus::Cancelled)
    {
        std::cout << "\n" << Console::red
                  << "Испытание прервано.\n"
                  << Console::reset;

        return -1;
    }

    Console::clearScreen();

    std::cout << Console::purple << Console::bold;
    std::cout << "\n========================================\n";
    std::cout << "            ЗАКОНОМЕРНОСТИ\n";
    std::cout << "========================================\n";
    std::cout << Console::reset;

    // Создаём и перемешиваем порядок заданий
    std::array<int, 5> order;
    std::iota(order.begin(), order.end(), 0);

    std::shuffle(order.begin(), order.end(), gen);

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
                c2 = (c1 == 'Z')
                    ? 'A'
                    : static_cast<char>(c1 + 1);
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

            std::uniform_int_distribution<int> safeStartDist(
                0,
                25 - step * 5
            );

            char startChar = static_cast<char>(
                'A' + safeStartDist(gen)
            );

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

        std::uniform_int_distribution<int> missingDist(
            1,
            static_cast<int>(pattern.size()) - 1
        );

        int missingIndex = missingDist(gen);
        char correctAnswer = pattern[missingIndex];

        pattern[missingIndex] = '?';

        std::cout << "\n" << Console::cyan << Console::bold;
        std::cout << "Раунд " << round + 1 << " из 5\n";
        std::cout << Console::reset;

        std::cout << "Последовательность: ";

        for (size_t i = 0; i < pattern.size(); ++i)
        {
            if (pattern[i] == '?')
            {
                std::cout << Console::gold << Console::bold
                          << "[?]" << Console::reset;
            }
            else
            {
                std::cout << pattern[i];
            }

            if (i + 1 < pattern.size())
            {
                std::cout << ' ';
            }
        }

        std::cout << "\n\nКакой символ должен стоять на месте [?]?\n";

        std::string answer;
        long long elapsedSeconds = 0;

        std::cout << Console::cyan
                  << "Ваш ответ: "
                  << Console::reset;

        InputStatus status = readLineWithTimeout(
            answer,
            timeLimit,
            &elapsedSeconds
        );

        if (status == InputStatus::Cancelled)
        {
            std::cout << "\n" << Console::red
                      << "Испытание прервано.\n"
                      << Console::reset;

            return -1;
        }

        if (status == InputStatus::Timeout)
        {
            std::cout << Console::red
                      << "Время вышло! +0 баллов\n"
                      << Console::reset;

            std::cout << "Правильный ответ: "
                      << Console::green << correctAnswer
                      << Console::reset << '\n';
        }
        else if (
            answer.size() == 1 &&
            static_cast<char>(
                std::toupper(
                    static_cast<unsigned char>(answer.front())
                )
            ) == correctAnswer
        )
        {
            std::cout << Console::green << Console::bold
                      << "Верно! +20 баллов\n"
                      << Console::reset;

            score += 20;
        }
        else
        {
            std::cout << Console::red
                      << "Неверно. +0 баллов\n"
                      << Console::reset;

            std::cout << "Правильный ответ: "
                      << Console::green << correctAnswer
                      << Console::reset << '\n';
        }

        std::cout << "Текущий результат: "
                  << Console::cyan << Console::bold
                  << score << "/100 баллов\n"
                  << Console::reset;
    }

    std::cout << "\n" << Console::green << Console::bold;
    std::cout << "Испытание «ЗАКОНОМЕРНОСТИ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";
    std::cout << Console::reset;

    return score;
}
