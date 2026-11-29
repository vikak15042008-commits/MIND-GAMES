#include "../include/game.h"

#include <limits>

namespace
{
    int readNumber()
    {
        int number;

        while (!(std::cin >> number))
        {
            std::cout << "Please enter a valid number: ";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
        }

        return number;
    }
}

int playMath()
{
    std::cout << "\n====================================\n";
    std::cout << "                MATH\n";
    std::cout << "====================================\n";
    std::cout << "Solve the mathematical problems.\n";
    std::cout << "There are 5 rounds. Each correct answer gives 20 points.\n";

    const int firstNumbers[5] = {15, 8, 72, 144, 25};
    const int secondNumbers[5] = {27, 7, 9, 12, 16};

    const char operations[5] = {'+', '*', '/', '/', '*'};
    const int answers[5] = {42, 56, 8, 12, 400};

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::cout << "\nRound " << round + 1 << " of 5\n";

        std::cout << firstNumbers[round] << " "
                  << operations[round] << " "
                  << secondNumbers[round] << " = ?\n";

        std::cout << "Your answer: ";

        int answer = readNumber();

        if (answer == answers[round])
        {
            std::cout << "Correct! +20 points\n";
            score += 20;
        }
        else
        {
            std::cout << "Incorrect. +0 points\n";
            std::cout << "Correct answer: " << answers[round] << '\n';
        }

        std::cout << "Current score: " << score << "/100\n";
    }

    std::cout << "\nMATH completed!\n";
    std::cout << "Your score: " << score << "/100\n";

    return score;
}