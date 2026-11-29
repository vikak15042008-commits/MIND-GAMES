#include "../include/game.h"

#include <string>

int playPattern()
{
    std::cout << "\n====================================\n";
    std::cout << "              PATTERN\n";
    std::cout << "====================================\n";
    std::cout << "Find the missing symbol in each pattern.\n";
    std::cout << "There are 5 rounds. Each correct answer gives 20 points.\n";

    const std::string patterns[5] =
    {
        "A B A B A ?",
        "X Y Z X Y ?",
        "1 2 3 1 2 ?",
        "* # * # * ?",
        "A C E G ?"
    };

    const char answers[5] =
    {
        'B', 'Z', '3', '#', 'I'
    };

    int score = 0;

    for (int round = 0; round < 5; ++round)
    {
        std::cout << "\nRound " << round + 1 << " of 5\n";
        std::cout << "Pattern: " << patterns[round] << '\n';
        std::cout << "Enter the missing symbol: ";

        std::string answer;
        std::cin >> answer;

        if (answer.size() == 1 && answer[0] == answers[round])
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

    std::cout << "\nPATTERN completed!\n";
    std::cout << "Your score: " << score << "/100\n";

    return score;
}