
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

// Отображение итоговых результатов
void showResults(const GameResults& results)
{
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "             ИТОГИ ИГРЫ\n";
    std::cout << "========================================\n";

    std::cout << "\nИгрок: " << results.playerName << "\n";

    std::cout << "\nРЕЗУЛЬТАТЫ ИСПЫТАНИЙ:\n";
    std::cout << "----------------------------------------\n";

    std::cout << "ПАМЯТЬ:          "
              << results.memoryScore << "/100\n";

    std::cout << "ВНИМАНИЕ:        "
              << results.attentionScore << "/100\n";

    std::cout << "ЛОГИКА:          "
              << results.logicScore << "/100\n";

    std::cout << "МАТЕМАТИКА:      "
              << results.mathScore << "/100\n";

    std::cout << "ЗАКОНОМЕРНОСТИ:  "
              << results.patternScore << "/100\n";

    std::cout << "----------------------------------------\n";

    std::cout << "ОБЩИЙ РЕЗУЛЬТАТ: "
              << results.totalScore << "/500 баллов\n";

    // Определение уровня игрока
    std::string level;

    if (results.totalScore >= 450)
    {
        level = "ГЕНИЙ";
    }
    else if (results.totalScore >= 350)
    {
        level = "АНАЛИТИК";
    }
    else if (results.totalScore >= 250)
    {
        level = "МЫСЛИТЕЛЬ";
    }
    else if (results.totalScore >= 150)
    {
        level = "НАБЛЮДАТЕЛЬ";
    }
    else
    {
        level = "НОВИЧОК";
    }

    std::cout << "\nВАШ УРОВЕНЬ: " << level << "\n";

    // Определение сильной и слабой сторон
    const int scores[5] =
    {
        results.memoryScore,
        results.attentionScore,
        results.logicScore,
        results.mathScore,
        results.patternScore
    };

    const std::string names[5] =
    {
        "ПАМЯТЬ",
        "ВНИМАНИЕ",
        "ЛОГИКА",
        "МАТЕМАТИКА",
        "ЗАКОНОМЕРНОСТИ"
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

    std::cout << "\nВАША СИЛЬНАЯ СТОРОНА:\n";

    for (int i = 0; i < 5; ++i)
    {
        if (scores[i] == highest)
        {
            std::cout << "- " << names[i]
                      << " (" << highest << "/100)\n";
        }
    }

    std::cout << "\nЧТО МОЖНО УЛУЧШИТЬ:\n";

    for (int i = 0; i < 5; ++i)
    {
        if (scores[i] == lowest)
        {
            std::cout << "- " << names[i]
                      << " (" << lowest << "/100)\n";
        }
    }

    std::cout << "\n========================================\n";
    std::cout << "          СПАСИБО ЗА ИГРУ!\n";
    std::cout << "========================================\n";
}
