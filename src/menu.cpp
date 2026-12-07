#include "../include/console.h"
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

            std::cout << "Введите номер пункта: ";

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
        std::cout << "\n" << Console::gold
                << "Нажмите Enter, чтобы продолжить..."
                << Console::reset;

        std::cin.get();
    }

    // Запуск всех игровых испытаний
    void startGame()
    {
        GameResults results;

        Console::clearScreen();

        std::cout << Console::purple << Console::bold;
        std::cout << "\n========================================\n";
        std::cout << "               НОВАЯ ИГРА\n";
        std::cout << "========================================\n";
        std::cout << Console::reset;

        std::cout << "\nВведите ваше имя: ";
        std::getline(std::cin, results.playerName);

        if (results.playerName.empty())
        {
            results.playerName = "Игрок";
        }

        std::cout << "\n" << Console::green << Console::bold
                  << "Добро пожаловать, "
                  << results.playerName << "!\n"
                  << Console::reset;

        std::cout << "Приготовьтесь проверить свои способности!\n";

        std::cout << "\n" << Console::gray
                  << "Во время любого испытания нажмите Esc,"
                  << " чтобы прервать игру.\n"
                  << Console::reset;

        pauseForEnter();

                // Испытание «Память»
        results.memoryScore = playMemory();

        if (results.memoryScore == -1)
        {
            goto cancelled;
        }

        pauseForEnter();

        // Испытание «Внимание»
        results.attentionScore = playAttention();

        if (results.attentionScore == -1)
        {
            goto cancelled;
        }

        pauseForEnter();

        // Испытание «Логика»
        results.logicScore = playLogic();

        if (results.logicScore == -1)
        {
            goto cancelled;
        }

        pauseForEnter();

        // Испытание «Математика»
        results.mathScore = playMath();

        if (results.mathScore == -1)
        {
            goto cancelled;
        }

        pauseForEnter();

        // Испытание «Закономерности»
        results.patternScore = playPattern();

        if (results.patternScore == -1)
        {
            goto cancelled;
        }

        pauseForEnter();

        // Подсчёт и отображение итогового результата
        calculateResults(results);
        showResults(results);

        pauseForEnter();
        return;

        // Обработка прерывания игры
        cancelled:

        Console::clearScreen();

        std::cout << Console::red << Console::bold;
        std::cout << "\n========================================\n";
        std::cout << "                ИГРА ПРЕРВАНА\n";
        std::cout << "========================================\n";
        std::cout << Console::reset;

        std::cout << "\nИгра была прервана пользователем.\n";
        std::cout << "Незавершённый результат не учитывается.\n";

        pauseForEnter();
    }
}


void showMenu()
{
    bool running = true;

    while (running)
    {
        Console::clearScreen();

        std::cout << Console::cyan << Console::bold;
        std::cout << "  +==============================================+\n";
        std::cout << "  |                                              |\n";
        std::cout << "  |                 MIND GAMES                   |\n";
        std::cout << "  |             ПРОВЕРЬ СВОЙ РАЗУМ               |\n";
        std::cout << "  |                                              |\n";
        std::cout << "  +==============================================+\n";
        std::cout << Console::reset;

        std::cout << "\n";
        std::cout << Console::gray;
        std::cout << "             ИНТЕЛЛЕКТУАЛЬНАЯ ИГРА\n";
        std::cout << Console::reset;

        std::cout << "\n";
        std::cout << Console::gold << Console::bold;
        std::cout << "  +----------------------------------------------+\n";
        std::cout << "  |                  ГЛАВНОЕ МЕНЮ                |\n";
        std::cout << "  +----------------------------------------------+\n";
        std::cout << Console::reset;

        std::cout << "\n";
        std::cout << "   " << Console::green << "[1]"
                  << Console::reset << "  НАЧАТЬ ИГРУ\n\n";

        std::cout << "   " << Console::cyan << "[2]"
                  << Console::reset << "  ПРАВИЛА ИГРЫ\n\n";

        std::cout << "   " << Console::purple << "[3]"
                  << Console::reset << "  О ПРОЕКТЕ\n\n";

        std::cout << "   " << Console::red << "[4]"
                  << Console::reset << "  ВЫХОД\n\n";

        std::cout << Console::gray;
        std::cout << "  ----------------------------------------------\n";
        std::cout << Console::reset;

        std::cout << "\n";
        std::cout << Console::gold << "  Ваш выбор: "
                  << Console::reset;

        int choice = readMenuChoice();

        switch (choice)
        {
            case 1:
                startGame();
                break;

            case 2:
                Console::clearScreen();
                showRules();
                break;

            case 3:
                Console::clearScreen();
                showAbout();
                break;

            case 4:
                std::cout << "\n"
                          << Console::cyan
                          << "  Спасибо за игру!\n"
                          << "  До новых встреч!\n"
                          << Console::reset;

                running = false;
                break;

            default:
                if (choice == -1)
                {
                    running = false;
                }
                else
                {
                    std::cout << Console::red
                              << "\n  Неверный выбор. "
                              << "Введите число от 1 до 4.\n"
                              << Console::reset;
                }
                break;
        }
    }
}


// Правила игры
void showRules()
{
    Console::clearScreen();

    std::cout << Console::gold << Console::bold;
    std::cout << "\n  ========================================\n";
    std::cout << "                 ПРАВИЛА ИГРЫ\n";
    std::cout << "  ========================================\n";
    std::cout << Console::reset;

    std::cout << "\n  В игре вас ждут пять испытаний:\n\n";

    std::cout << Console::cyan << "  1. ПАМЯТЬ"
              << Console::reset
              << " — запоминайте последовательности чисел.\n";

    std::cout << Console::cyan << "  2. ВНИМАНИЕ"
              << Console::reset
              << " — находите и считайте символы.\n";

    std::cout << Console::cyan << "  3. ЛОГИКА"
              << Console::reset
              << " — продолжайте числовые последовательности.\n";

    std::cout << Console::cyan << "  4. МАТЕМАТИКА"
              << Console::reset
              << " — решайте математические примеры.\n";

    std::cout << Console::cyan << "  5. ЗАКОНОМЕРНОСТИ"
              << Console::reset
              << " — находите пропущенные символы.\n";

    std::cout << "\n" << Console::gold
              << "  СИСТЕМА НАЧИСЛЕНИЯ БАЛЛОВ:\n"
              << Console::reset;

    std::cout << "  - В каждом испытании пять заданий.\n";
    std::cout << "  - За правильный ответ начисляется 20 баллов.\n";
    std::cout << "  - Максимум за испытание — 100 баллов.\n";
    std::cout << "  - Максимальный результат — 500 баллов.\n";

    pauseForEnter();
    Console::clearScreen();
}

// Информация о проекте
void showAbout()
{
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "                 О ПРОЕКТЕ\n";
    std::cout << "========================================\n";

    std::cout << "\nMIND GAMES — ПРОВЕРЬ СВОЙ РАЗУМ\n\n";

    std::cout << "Образовательная консольная игра, написанная на C++.\n";
    std::cout << "Проект включает пять интеллектуальных испытаний.\n\n";

    std::cout << "Игра помогает тренировать:\n";
    std::cout << "- Память\n";
    std::cout << "- Внимание\n";
    std::cout << "- Логическое мышление\n";
    std::cout << "- Математические навыки\n";
    std::cout << "- Распознавание закономерностей\n\n";

    std::cout << "Разработано в рамках студенческого командного проекта.\n";

    pauseForEnter();
}
