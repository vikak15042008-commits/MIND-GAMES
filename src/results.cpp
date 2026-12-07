
#include "../include/console.h"
#include "../include/game.h"

#include <iostream>
#include <string>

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
    Console::clearScreen();
    // Заголовок итогового экрана
    std::cout << "\n";
    std::cout << Console::purple << Console::bold;
    std::cout << "========================================\n";
    std::cout << "               ИТОГИ ИГРЫ\n";
    std::cout << "========================================\n";
    std::cout << Console::reset;

    // Имя игрока
    std::cout << "\n";
    std::cout << Console::gold << Console::bold
              << "ИГРОК: "
              << Console::white << results.playerName
              << Console::reset << "\n";

    // Результаты отдельных испытаний
    std::cout << "\n";
    std::cout << Console::cyan << Console::bold
              << "              РЕЗУЛЬТАТЫ ИСПЫТАНИЙ\n"
              << Console::reset;

    std::cout << Console::gray
              << "----------------------------------------\n"
              << Console::reset;

    std::cout << Console::cyan << "  ПАМЯТЬ:          "
              << Console::green << Console::bold
              << results.memoryScore << "/100\n"
              << Console::reset;

    std::cout << Console::cyan << "  ВНИМАНИЕ:        "
              << Console::green << Console::bold
              << results.attentionScore << "/100\n"
              << Console::reset;

    std::cout << Console::cyan << "  ЛОГИКА:          "
              << Console::green << Console::bold
              << results.logicScore << "/100\n"
              << Console::reset;

    std::cout << Console::cyan << "  МАТЕМАТИКА:      "
              << Console::green << Console::bold
              << results.mathScore << "/100\n"
              << Console::reset;

    std::cout << Console::cyan << "  ЗАКОНОМЕРНОСТИ:  "
              << Console::green << Console::bold
              << results.patternScore << "/100\n"
              << Console::reset;

    std::cout << Console::gray
              << "----------------------------------------\n"
              << Console::reset;

    // Общий результат
    std::cout << "\n";
    std::cout << Console::gold << Console::bold
              << "          ОБЩИЙ РЕЗУЛЬТАТ\n"
              << "             "
              << results.totalScore << "/500 БАЛЛОВ\n"
              << Console::reset;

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

    // Главный акцент итогового экрана — уровень игрока
    std::cout << "\n\n";
    std::cout << Console::purple << Console::bold;
    std::cout << "========================================\n";
    std::cout << "                                        \n";
    std::cout << "             ВАШ УРОВЕНЬ                \n";
    std::cout << "                                        \n";
    std::cout << "========================================\n";
    std::cout << Console::reset;

    std::cout << "\n";
    std::cout << Console::gold << Console::bold
              << "             >>> " << level << " <<<\n"
              << Console::reset;

    std::cout << "\n";
    std::cout << Console::purple << Console::bold;
    std::cout << "========================================\n";
    std::cout << Console::reset;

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

    // Сильная сторона игрока
    std::cout << "\n";
    std::cout << Console::green << Console::bold
              << "  ВАША СИЛЬНАЯ СТОРОНА:\n"
              << Console::reset;

    for (int i = 0; i < 5; ++i)
    {
        if (scores[i] == highest)
        {
            std::cout << Console::green << Console::bold
                      << "  + " << names[i]
                      << " (" << highest << "/100)\n"
                      << Console::reset;
        }
    }

    // Область для улучшения
    std::cout << "\n";
    std::cout << Console::red << Console::bold
              << "  ЧТО МОЖНО УЛУЧШИТЬ:\n"
              << Console::reset;

    for (int i = 0; i < 5; ++i)
    {
        if (scores[i] == lowest)
        {
            std::cout << Console::red
                      << "  - " << names[i]
                      << " (" << lowest << "/100)\n"
                      << Console::reset;
        }
    }

    // Завершение игры
    std::cout << "\n";
    std::cout << Console::purple << Console::bold;
    std::cout << "========================================\n";
    std::cout << "                                        \n";
    std::cout << "           СПАСИБО ЗА ИГРУ!             \n";
    std::cout << "                                        \n";
    std::cout << "========================================\n";
    std::cout << Console::reset;
}
