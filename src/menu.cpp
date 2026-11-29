
#include "../include/game.h"

#include <limits>

// Вспомогательные функции
namespace
{
    // Чтение пункта меню
    int readMenuChoice()
    {
        int choice;

        while (!(std::cin >> choice))
        {
            if (std::cin.eof())
            {
                return -1;
            }

            std::cout << "Please enter a number: ";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return choice;
    }

    // Ожидание нажатия Enter
    void pauseForEnter()
    {
        std::cout << "\nPress ENTER to continue...";
        std::cin.get();
    }

    // Запуск всех игровых испытаний
    void startGame()
    {
        GameResults results;

        std::cout << "\n====================================\n";
        std::cout << "          START GAME\n";
        std::cout << "====================================\n";

        std::cout << "Enter your name: ";
        std::getline(std::cin, results.playerName);

        if (results.playerName.empty())
        {
            results.playerName = "Player";
        }

        std::cout << "\nWelcome, " << results.playerName << "!\n";
        std::cout << "Let's test your mind!\n";

        pauseForEnter();

        results.memoryScore = playMemory();
        results.attentionScore = playAttention();
        results.logicScore = playLogic();
        results.mathScore = playMath();
        results.patternScore = playPattern();

        calculateResults(results);
        showResults(results);

        pauseForEnter();
    }
}

// Главное меню
void showMenu()
{
    bool running = true;

    while (running)
    {
        std::cout << "\n";
        std::cout << "====================================\n";
        std::cout << "          MIND GAMES\n";
        std::cout << "          TEST YOUR MIND\n";
        std::cout << "====================================\n";

        std::cout << "\n";
        std::cout << "  1. START GAME\n";
        std::cout << "  2. RULES\n";
        std::cout << "  3. ABOUT\n";
        std::cout << "  4. EXIT\n";
        std::cout << "\n";
        std::cout << "Choose an option: ";

        int choice = readMenuChoice();

        switch (choice)
        {
            case 1:
                startGame();
                break;

            case 2:
                showRules();
                break;

            case 3:
                showAbout();
                break;

            case 4:
                std::cout << "\nThank you for playing MIND GAMES!\n";
                std::cout << "Goodbye!\n";
                running = false;
                break;

            default:
                if (choice == -1)
                {
                    running = false;
                }
                else
                {
                    std::cout << "\nInvalid option. Please choose 1-4.\n";
                }
                break;
        }
    }
}

// Правила игры
void showRules()
{
    std::cout << "\n====================================\n";
    std::cout << "              RULES\n";
    std::cout << "====================================\n";

    std::cout << "\nThe game contains 5 challenges:\n\n";

    std::cout << "1. MEMORY - Remember number sequences.\n";
    std::cout << "2. ATTENTION - Find and count symbols.\n";
    std::cout << "3. LOGIC - Solve number sequences.\n";
    std::cout << "4. MATH - Solve mathematical problems.\n";
    std::cout << "5. PATTERN - Find missing symbols.\n";

    std::cout << "\nScoring system:\n";
    std::cout << "- Each challenge contains 5 rounds.\n";
    std::cout << "- Each correct answer gives 20 points.\n";
    std::cout << "- Maximum score per challenge: 100 points.\n";
    std::cout << "- Maximum total score: 500 points.\n";

    pauseForEnter();
}

// Информация о проекте
void showAbout()
{
    std::cout << "\n====================================\n";
    std::cout << "              ABOUT\n";
    std::cout << "====================================\n";

    std::cout << "\nMIND GAMES - TEST YOUR MIND\n\n";

    std::cout << "An educational console game written in C++.\n";
    std::cout << "The project contains five mental challenges.\n\n";

    std::cout << "The game helps players practice:\n";
    std::cout << "- Memory\n";
    std::cout << "- Attention\n";
    std::cout << "- Logical thinking\n";
    std::cout << "- Mathematical skills\n";
    std::cout << "- Pattern recognition\n\n";

    std::cout << "Developed as a student team project.\n";

    pauseForEnter();
}
