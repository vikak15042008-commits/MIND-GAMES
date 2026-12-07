
#include "../include/console.h"
#include "../include/game.h"

#include <iostream>
#include <random>
#include <array>
#include <numeric>
#include <algorithm>
#include <string>

// Испытание «Математика»
int playMath()
{
    Console::clearScreen();

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> typeDist(0, 5);
    std::uniform_int_distribution<int> numDist(2, 15);
    std::uniform_int_distribution<int> multDist(2, 9);
    std::uniform_int_distribution<int> rootDist(3, 14);

    const int timeLimit = 15;

    std::cout << Console::purple << Console::bold;
    std::cout << "\n========================================\n";
    std::cout << "               МАТЕМАТИКА\n";
    std::cout << "========================================\n";
    std::cout << Console::reset;

    std::cout << Console::white
              << "Решите математические примеры и уравнения.\n"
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
    std::cout << "               МАТЕМАТИКА\n";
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
        int correctAnswer = 0;

        std::cout << "\n" << Console::cyan << Console::bold;
        std::cout << "Раунд " << round + 1 << " из 5\n";
        std::cout << Console::reset;

        std::cout << Console::gold << Console::bold;

        if (type == 0)
        {
            int a = numDist(gen) + 5;
            int b = multDist(gen);
            int c = multDist(gen);

            correctAnswer = a + b * c;

            std::cout << a << " + " << b << " * " << c << " = ?\n";
        }
        else if (type == 1)
        {
            int b = numDist(gen);
            int diff = multDist(gen) + 1;
            int a = b + diff;
            int c = multDist(gen);

            correctAnswer = (a - b) * c;

            std::cout << "(" << a << " - " << b
                      << ") * " << c << " = ?\n";
        }
        else if (type == 2)
        {
            int quotient = multDist(gen) + 2;
            int b = multDist(gen);
            int a = quotient * b;
            int c = numDist(gen);

            correctAnswer = quotient + c;

            std::cout << a << " / " << b
                      << " + " << c << " = ?\n";
        }
        else if (type == 3)
        {
            int x = multDist(gen) + 1;
            int b = multDist(gen);
            int c = numDist(gen);
            int result = x * b + c;

            correctAnswer = x;

            std::cout << "Найдите '?': ? * " << b
                      << " + " << c << " = " << result << "\n";
        }
        else if (type == 4)
        {
            int a = rootDist(gen);
            int b = numDist(gen);

            correctAnswer = (a * a) + b;

            std::cout << a << "^2 + " << b << " = ?\n";
        }
        else
        {
            int root = rootDist(gen);
            int square = root * root;
            int b = multDist(gen);

            correctAnswer = root * b;

            std::cout << "sqrt(" << square << ") * "
                      << b << " = ?\n";
        }

        std::cout << Console::reset;

        int answer = 0;
        long long elapsedSeconds = 0;
        std::string input;

        std::cout << "\n" << Console::cyan
                  << "Ваш ответ: "
                  << Console::reset;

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
        }

        std::cout << "Текущий результат: "
                  << Console::cyan << Console::bold
                  << score << "/100 баллов\n"
                  << Console::reset;
    }

    std::cout << "\n" << Console::green << Console::bold;
    std::cout << "Испытание «МАТЕМАТИКА» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";
    std::cout << Console::reset;

    return score;
}
