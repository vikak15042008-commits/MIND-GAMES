
#include "../include/game.h"

#include <iostream>
#include <limits>
#include <random>
#include <chrono>
#include <algorithm>
#include <array>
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

// Испытание «Математика»
int playMath()
{
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> typeDist(0, 5);
    std::uniform_int_distribution<int> numDist(2, 15);
    std::uniform_int_distribution<int> multDist(2, 9);
    std::uniform_int_distribution<int> rootDist(3, 14);

    const int timeLimit = 10;

    std::cout << "\n========================================\n";
    std::cout << "                 МАТЕМАТИКА\n";
    std::cout << "========================================\n";
    std::cout << "Решите математические примеры и уравнения.\n";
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
        int correctAnswer = 0;

        std::cout << "\nРаунд " << round + 1 << " из 5\n";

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

            std::cout << "(" << a << " - " << b << ") * " << c << " = ?\n";
        }
        else if (type == 2)
        {
            int quotient = multDist(gen) + 2;
            int b = multDist(gen);
            int a = quotient * b;
            int c = numDist(gen);
            correctAnswer = quotient + c;

            std::cout << a << " / " << b << " + " << c << " = ?\n";
        }
        else if (type == 3)
        {
            int x = multDist(gen) + 1;
            int b = multDist(gen);
            int c = numDist(gen);
            int result = x * b + c;
            correctAnswer = x;

            std::cout << "Найдите '?':  ? * " << b << " + " << c << " = " << result << "\n";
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

            std::cout << "sqrt(" << square << ") * " << b << " = ?\n";
        }

        std::cout << "Ваш ответ(лимит " << timeLimit << "сек.): ";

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
            std::cout << "Верно! (" << elapsedSec << " сек.) +20 баллов\n";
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

    std::cout << "\nИспытание «МАТЕМАТИКА» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
