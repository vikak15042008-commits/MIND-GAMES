
#include "../include/game.h"

// Подсчёт общего количества баллов
void calculateResults(GameResults& results)
{
    results.totalScore =
        results.memoryScore +
        results.attentionScore +
        results.logicScore +
        results.mathScore +
        results.patternScore;
}

// Определение уровня игрока
void showResults(const GameResults& results)
{
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "              GAME RESULTS\n";
    std::cout << "========================================\n";

    std::cout << "\nPlayer: " << results.playerName << "\n";

    std::cout << "\nYour scores:\n";
    std::cout << "----------------------------------------\n";

    std::cout << "MEMORY:    " << results.memoryScore << "/100\n";
    std::cout << "ATTENTION: " << results.attentionScore << "/100\n";
    std::cout << "LOGIC:     " << results.logicScore << "/100\n";
    std::cout << "MATH:      " << results.mathScore << "/100\n";
    std::cout << "PATTERN:   " << results.patternScore << "/100\n";

    std::cout << "----------------------------------------\n";
    std::cout << "TOTAL SCORE: " << results.totalScore << "/500\n";

    std::string level;

    if (results.totalScore >= 450)
    {
        level = "GENIUS";
    }
    else if (results.totalScore >= 350)
    {
        level = "ANALYST";
    }
    else if (results.totalScore >= 250)
    {
        level = "THINKER";
    }
    else if (results.totalScore >= 150)
    {
        level = "OBSERVER";
    }
    else
    {
        level = "BEGINNER";
    }

    std::cout << "\nYOUR LEVEL: " << level << "\n";

    // Определение сильной и слабой стороны
    int scores[5] =
    {
        results.memoryScore,
        results.attentionScore,
        results.logicScore,
        results.mathScore,
        results.patternScore
    };

    const std::string names[5] =
    {
        "MEMORY",
        "ATTENTION",
        "LOGIC",
        "MATH",
        "PATTERN"
    };

    int highest = scores[0];
    int lowest = scores[0];

    for (int i = 1; i < 5; ++i)
    {
        if (scores[i] > highest)
        {
            highest = scores[i];
        }

        if (scores[i] < lowest)
        {
            lowest = scores[i];
        }
    }

    std::cout << "\nYOUR STRONGEST SKILL:\n";

    for (int i = 0; i < 5; ++i)
    {
        if (scores[i] == highest)
        {
            std::cout << "- " << names[i] << " (" << highest << "/100)\n";
        }
    }

    std::cout << "\nSKILL TO IMPROVE:\n";

    for (int i = 0; i < 5; ++i)
    {
        if (scores[i] == lowest)
        {
            std::cout << "- " << names[i] << " (" << lowest << "/100)\n";
        }
    }

    std::cout << "\n========================================\n";
    std::cout << "       THANK YOU FOR PLAYING!\n";
    std::cout << "========================================\n";
}
