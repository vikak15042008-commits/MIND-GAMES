
#include "../include/console.h"
#include "../include/game.h"

#include <iostream>
#include <random>
#include <vector>

// Испытание «Память»
int playMemory()
{
    Console::clearScreen();

    std::cout << Console::purple << Console::bold;
    std::cout << "\n====================================\n";
    std::cout << "               ПАМЯТЬ\n";
    std::cout << "====================================\n";
    std::cout << Console::reset;

    std::cout << Console::white
              << "Запоминайте последовательности чисел.\n"
              << "Сначала вы увидите числа, затем должны будете их повторить.\n"
              << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n\n"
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
    std::cout << "               ПАМЯТЬ\n";
    std::cout << "====================================\n";
    std::cout << Console::reset;
    std::random_device device;
    std::mt19937 generator(device());
    std::uniform_int_distribution<int> digit(0, 9);

    int score = 0;

    for (int round = 1; round <= 5; ++round)
    {
        int sequenceLength = round + 2;
        std::vector<int> sequence;

        for (int i = 0; i < sequenceLength; ++i)
        {
            sequence.push_back(digit(generator));
        }

        std::cout << "\n" << Console::cyan << Console::bold;
        std::cout << "Раунд " << round << " из 5\n";
        std::cout << Console::reset;

        std::cout << "Запомните последовательность:\n\n";

        std::cout << Console::gold << Console::bold;

        for (int number : sequence)
        {
            std::cout << number << " ";
        }

        std::cout << Console::reset;

        std::cout << "\n\nУ вас есть 10 секунд, чтобы запомнить числа.\n";
        std::cout << "Нажмите Enter, чтобы скрыть их раньше.\n";

        InputStatus status = waitForEnterWithTimeout(10);

        if (status == InputStatus::Cancelled)
        {
            std::cout << "\n" << Console::red
                      << "Испытание прервано.\n"
                      << Console::reset;

            return -1;
        }

        Console::clearScreen();

        std::cout << Console::purple << Console::bold;
        std::cout << "\n              ПАМЯТЬ\n";
        std::cout << "====================================\n";
        std::cout << Console::reset;

        std::cout << "Раунд " << round << " из 5\n";
        std::cout << "Введите " << sequenceLength
                  << " чисел в правильном порядке:\n\n";

        bool correct = true;

        for (int i = 0; i < sequenceLength; ++i)
        {
            int answer = 0;

            std::cout << Console::cyan
                      << "Число " << i + 1 << ": "
                      << Console::reset;

            InputStatus inputStatus = readNumber(answer);

            if (inputStatus == InputStatus::Cancelled)
            {
                std::cout << "\n" << Console::red
                          << "Испытание прервано.\n"
                          << Console::reset;

                return -1;
            }

            if (answer != sequence[i])
            {
                correct = false;
            }
        }

        if (correct)
        {
            std::cout << "\n" << Console::green << Console::bold
                      << "Правильно! +20 баллов\n"
                      << Console::reset;

            score += 20;
        }
        else
        {
            std::cout << "\n" << Console::red
                      << "Неправильно. +0 баллов\n"
                      << Console::reset;

            std::cout << "Правильная последовательность: "
                      << Console::gold;

            for (int number : sequence)
            {
                std::cout << number << " ";
            }

            std::cout << Console::reset << "\n";
        }

        std::cout << "\nТекущий результат: "
                  << Console::cyan << Console::bold
                  << score << "/100 баллов\n"
                  << Console::reset;
    }

    std::cout << "\n" << Console::green << Console::bold;
    std::cout << "Испытание «ПАМЯТЬ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";
    std::cout << Console::reset;

    return score;
}
