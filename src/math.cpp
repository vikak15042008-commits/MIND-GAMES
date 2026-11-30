#include "../include/game.h"
#include <iostream>
#include <limits>
#include <random>
#include <chrono>

namespace
{
    int readNumber()
    {
        int number;

        while (!(std::cin >> number))
        {
            std::cout << "Please enter a valid number: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        return number;
    }
}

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
    std::cout << "                 MATH\n";
    std::cout << "========================================\n";
    std::cout << "Solve the mathematical problems and equations.\n";
    std::cout << "There are 5 rounds. You have " << timeLimit << " seconds per round!\n";

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        int type = typeDist(gen);
        int correctAnswer = 0;

        std::cout << "\nRound " << round + 1 << " of 5\n";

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

            std::cout << "Find '?':  ? * " << b << " + " << c << " = " << result << "\n";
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

        std::cout << "Your answer (" << timeLimit << "s limit): ";

        auto startTime = std::chrono::steady_clock::now();
        int answer = readNumber();
        auto endTime = std::chrono::steady_clock::now();

        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
        long long elapsedSec = elapsedMs / 1000;

        if (elapsedMs > timeLimit * 1000)
        {
            std::cout << "Time's up! (" << elapsedSec << "s). +0 points\n";
            std::cout << "Correct answer: " << correctAnswer << '\n';
        }
        else if (answer == correctAnswer)
        {
            std::cout << "Correct! (" << elapsedSec << "s) +20 points\n";
            score += 20;
        }
        else
        {
            std::cout << "Incorrect. +0 points\n";
            std::cout << "Correct answer: " << correctAnswer << '\n';
        }

        std::cout << "Current score: " << score << "/100\n";
    }

    std::cout << "\nMATH completed!\n";
    std::cout << "Your score: " << score << "/100\n";

    return score;
}