
#include "../include/game.h"

#include <iostream>
#include <limits>
#include <random>
#include <chrono>
#include <array>
#include <algorithm>
#include <numeric>

// Вспомогательная функция для чтения числа
namespace
{
    int readNumber()
    {
        int number;

        while (!(std::cin >> number))
        {
            std::cout << "Введите корректное число: ";

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        return number;
    }
}

// Испытание «Логика»
int playLogic()
{
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> typeDist(0, 3);
    std::uniform_int_distribution<int> startDist(1, 5);
    std::uniform_int_distribution<int> stepDist(2, 5);
    std::uniform_int_distribution<int> missingDist(1, 4);

    const int timeLimit = 10;

    std::cout << "\n========================================\n";
    std::cout << "                 ЛОГИКА\n";
    std::cout << "========================================\n";
    std::cout << "Найдите пропущенное число в каждой последовательности.\n";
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

        std::cout << "\nРаунд " << round + 1 << " из 5\n";
        std::cout << "Последовательность: ";

        for (int i = 0; i < 5; ++i)
        {
            if (i == missingIndex)
            {
                std::cout << "? ";
            }
            else
            {
                std::cout << seq[i] << " ";
            }
        }

        std::cout << "\nВаш ответ(лимит " << timeLimit << " сек.): ";

        auto startTime = std::chrono::steady_clock::now();
        int answer = readNumber();
        auto endTime = std::chrono::steady_clock::now();

        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
        long long elapsedSec = elapsedMs / 1000;

        if (elapsedMs > timeLimit * 1000)
        {
            std::cout << "Время вышло! (" << elapsedSec << "сек.). +0 баллов\n";
            std::cout << "Правильный ответ: " << correctAnswer << '\n';
        }
        else if (answer == correctAnswer)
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

    std::cout << "\nИспытание «ЛОГИКА» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
