
#include "../include/console.h"
#include "../include/game.h"

#include <iostream>
#include <random>
#include <array>
#include <algorithm>
#include <numeric>

// Испытание «Логика»
int playLogic()
{
    Console::clearScreen();

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> typeDist(0, 3);
    std::uniform_int_distribution<int> startDist(1, 5);
    std::uniform_int_distribution<int> stepDist(2, 5);
    std::uniform_int_distribution<int> missingDist(1, 4);

    const int timeLimit = 20;

    std::cout << Console::purple << Console::bold;
    std::cout << "\n========================================\n";
    std::cout << "                 ЛОГИКА\n";
    std::cout << "========================================\n";
    std::cout << Console::reset;

    std::cout << Console::white
              << "Найдите пропущенное число в каждой последовательности.\n"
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
    std::cout << "                 ЛОГИКА\n";
    std::cout << "========================================\n";
    std::cout << Console::reset;

    // Создаём и перемешиваем порядок заданий
    std::array<int, 5> order;
    std::iota(order.begin(), order.end(), 0);

    std::shuffle(order.begin(), order.end(), gen);

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::array<int, 5> seq{};

        int type = typeDist(gen);
        int start = startDist(gen);
        int step = stepDist(gen);

        if (type == 0)
        {
            for (int i = 0; i < 5; ++i)
            {
                seq[i] = start + i * step;
            }
        }
        else if (type == 1)
        {
            seq[0] = start;

            for (int i = 1; i < 5; ++i)
            {
                seq[i] = seq[i - 1] * step;
            }
        }
        else if (type == 2)
        {
            seq[0] = start;

            for (int i = 1; i < 5; ++i)
            {
                seq[i] = seq[i - 1] * 2 + step;
            }
        }
        else
        {
            seq[0] = start;
            seq[1] = start + step;

            for (int i = 2; i < 5; ++i)
            {
                seq[i] = seq[i - 1] + seq[i - 2];
            }
        }

        int missingIndex = missingDist(gen);
        int correctAnswer = seq[missingIndex];

        std::cout << "\n" << Console::cyan << Console::bold;
        std::cout << "Раунд " << round + 1 << " из 5\n";
        std::cout << Console::reset;

        std::cout << "Последовательность: ";

        for (int i = 0; i < 5; ++i)
        {
            if (i == missingIndex)
            {
                std::cout << Console::gold << Console::bold
                          << "? " << Console::reset;
            }
            else
            {
                std::cout << seq[i] << " ";
            }
        }

        std::cout << "\n\n";

        int answer = 0;
        long long elapsedSeconds = 0;

        std::cout << Console::cyan << "Ваш ответ: "
                  << Console::reset;

        std::string input;

        InputStatus status = readLineWithTimeout(
            input,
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
        else
        {
            try
            {
                size_t position = 0;
                answer = std::stoi(input, &position);

                if (position != input.size())
                {
                    answer = 0;
                }
            }
            catch (...)
            {
                answer = 0;
            }

            if (answer == correctAnswer)
            {
                std::cout << Console::green << Console::bold
                          << "Верно! +" << 20 << " баллов\n"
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
        }

        std::cout << "Текущий результат: "
                  << Console::cyan << Console::bold
                  << score << "/100 баллов\n"
                  << Console::reset;
    }

    std::cout << "\n" << Console::green << Console::bold;
    std::cout << "Испытание «ЛОГИКА» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";
    std::cout << Console::reset;

    return score;
}
