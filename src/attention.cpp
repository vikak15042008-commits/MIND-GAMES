#include "../include/game.h"

#include <limits>
#include <string>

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

int playAttention()
{
    std::cout << "\n====================================\n";
    std::cout << " ATTENTION\n";
    std::cout << "====================================\n";
    std::cout << "Count how many times the target letter appears.\n";
    std::cout << "There are 5 rounds. Each correct answer gives 20 points.\n";

    const std::string sequences[5] =
    {
        "ABACADAEAF",
        "XXYXXZXYXX",
        "MNMOMPMQMM",
        "1234512345",
        "QWERTYQWERTY"
    };

    const char targets[5] =
    {
        'A', 'X', 'M', '2', 'Q'
    };

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::cout << "\nRound " << round + 1 << " of 5\n";

        std::cout << "Sequence: " << sequences[round] << '\n';
        std::cout << "How many times does the symbol '"
                  << targets[round] << "' appear?\n";

        int correctCount = 0;

        for (char symbol : sequences[round])
        {
            if (symbol == targets[round])
            {
                ++correctCount;
            }
        }

        std::cout << "Your answer: ";
        int answer = readNumber();

        if (answer == correctCount)
        {
            std::cout << "Correct! +20 points\n";
            score += 20;
        }
        else
        {
            std::cout << "Incorrect. +0 points\n";
            std::cout << "Correct answer: " << correctCount << '\n';
        }

        std::cout << "Current score: " << score << "/100\n";
    }

    std::cout << "\nATTENTION completed!\n";
    std::cout << "Your score: " << score << "/100\n";

    return score;
}