#include "../include/game.h"
#include <iostream>
#include <limits>
#include <random>
#include <chrono>
#include <array>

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
    std::cout << "                 LOGIC\n";
    std::cout << "========================================\n";
    std::cout << "Find the missing number in each sequence.\n";
    std::cout << "There are 5 rounds. You have " << timeLimit << " seconds per round!\n";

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

        std::cout << "\nRound " << round + 1 << " of 5\n";
        std::cout << "Sequence: ";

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

        std::cout << "\nYour answer (" << timeLimit << "s limit): ";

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

    std::cout << "\nLOGIC completed!\n";
    std::cout << "Your score: " << score << "/100\n";

    return score;
}