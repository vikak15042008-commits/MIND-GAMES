#include "../include/game.h"

#include <limits>
#include <random>
#include <vector>

// Считывание целого числа с защитой от некорректного ввода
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

int playMemory()
{
    std::cout << "\n====================================\n";
    std::cout << " MEMORY\n";
    std::cout << "====================================\n";
    std::cout << "Remember the sequence of numbers.\n";
    std::cout << "You will see the sequence and then enter it.\n";
    std::cout << "There are 5 rounds. Each correct answer gives 20 points.\n";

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

        std::cout << "\nRound " << round << " of 5\n";
        std::cout << "Remember these numbers:\n\n";

        for (int number : sequence)
        {
            std::cout << number << " ";
        }

        std::cout << "\n\nPress ENTER when you are ready to hide the sequence.";

        if (round == 1){
            std :: cin.get();
        }
        else{
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
        std::cin.get();
        }

        // Прокручиваем экран, чтобы скрыть последовательность
        for (int i = 0; i < 30; ++i)
        {
            std::cout << '\n';
        }

        std::cout << "Enter the " << sequenceLength
                  << " numbers in the correct order:\n";

        bool correct = true;

        for (int i = 0; i < sequenceLength; ++i)
        {
            int answer = readNumber();

            if (answer != sequence[i])
            {
                correct = false;
            }
        }

        if (correct)
        {
            std::cout << "Correct! +20 points\n";
            score += 20;
        }
        else
        {
            std::cout << "Incorrect sequence. +0 points\n";
            std::cout << "Correct sequence: ";

            for (int number : sequence)
            {
                std::cout << number << " ";
            }

            std::cout << '\n';
        }

        std::cout << "Current score: " << score << "/100\n";
    }

    std::cout << "\nMEMORY completed!\n";
    std::cout << "Your score: " << score << "/100\n";

    return score;
}