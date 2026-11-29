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

int playLogic()
{
    std::cout << "\n====================================\n";
    std::cout << "               LOGIC\n";
    std::cout << "====================================\n";
    std::cout << "Find the next number in each sequence.\n";
    std::cout << "There are 5 rounds. Each correct answer gives 20 points.\n";

    const int sequences[5][4] =
    {
        {2, 4, 6, 8},
        {3, 6, 12, 24},
        {5, 10, 15, 20},
        {1, 4, 9, 16},
        {2, 5, 10, 17}
    };

    const int answers[5] =
    {
        10, 48, 25, 25, 26
    };

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::cout << "\nRound " << round + 1 << " of 5\n";

        std::cout << "Sequence: ";

        for (int i = 0; i < 4; ++i)
        {
            std::cout << sequences[round][i] << " ";
        }

        std::cout << "?\n";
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

    std::cout << "\nLOGIC completed!\n";
    std::cout << "Your score: " << score << "/100\n";

    return score;
}