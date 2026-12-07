
#include "../include/console.h"
#include "../include/game.h"

#include <iostream>
#include <string>
#include <array>
#include <algorithm>
#include <random>

// Испытание «Внимание»
int playAttention()
{
    Console::clearScreen();

    std::cout << Console::purple << Console::bold;
    std::cout << "\n====================================\n";
    std::cout << "              ВНИМАНИЕ\n";
    std::cout << "====================================\n";
    std::cout << Console::reset;

    std::cout << Console::white
              << "Посчитайте, сколько раз встречается заданный символ.\n"
              << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n"
              << "На каждый ответ даётся 10 секунд.\n\n"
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
    std::cout << "\n====================================\n";
    std::cout << "              ВНИМАНИЕ\n";
    std::cout << "====================================\n";
    std::cout << Console::reset;
    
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

        std::cout << "\n" << Console::cyan << Console::bold;
        std::cout << "Раунд " << round + 1 << " из 5\n";
        std::cout << Console::reset;

        std::cout << "Последовательность: "
                  << Console::gold << Console::bold
                  << sequences[task]
                  << Console::reset << '\n';

        std::cout << "Сколько раз встречается символ '"
                  << Console::gold << targets[task]
                  << Console::reset << "'?\n";

        int correctCount = 0;

        for (char symbol : sequences[task])
        {
            if (symbol == targets[task])
            {
                ++correctCount;
            }
        }

        std::string input;

        std::cout << Console::cyan
                  << "Ваш ответ: "
                  << Console::reset;

        InputStatus status = readLineWithTimeout(input, 10);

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
                      << Console::green << correctCount
                      << Console::reset << '\n';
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
                std::cout << Console::green << Console::bold
                          << "Правильно! +20 баллов\n"
                          << Console::reset;

                score += 20;
            }
            else
            {
                std::cout << Console::red
                          << "Неправильно. +0 баллов\n"
                          << Console::reset;

                std::cout << "Правильный ответ: "
                          << Console::green << correctCount
                          << Console::reset << '\n';
            }
        }

        std::cout << "Текущий результат: "
                  << Console::cyan << Console::bold
                  << score << "/100 баллов\n"
                  << Console::reset;
    }

    std::cout << "\n" << Console::green << Console::bold;
    std::cout << "Испытание «ВНИМАНИЕ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";
    std::cout << Console::reset;

    return score;
}
