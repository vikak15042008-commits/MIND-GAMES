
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
        std::cout << "\nНажмите Enter, чтобы продолжить...";
        std::cin.get();
    }

    // Запуск всех игровых испытаний
    void startGame()
    {
        GameResults results;

        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "               НОВАЯ ИГРА\n";
        std::cout << "========================================\n";

        std::cout << "\nВведите ваше имя: ";
        std::getline(std::cin, results.playerName);

        if (results.playerName.empty())
        {
            results.playerName = "Игрок";
        }

        std::cout << "\nДобро пожаловать, "
                  << results.playerName << "!\n";
        std::cout << "Приготовьтесь проверить свои способности!\n";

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
        std::cout << "========================================\n";
        std::cout << "              MIND GAMES\n";
        std::cout << "          ПРОВЕРЬ СВОЙ РАЗУМ\n";
        std::cout << "========================================\n";

        std::cout << "\n";
        std::cout << "  1. НАЧАТЬ ИГРУ\n";
        std::cout << "  2. ПРАВИЛА ИГРЫ\n";
        std::cout << "  3. О ПРОЕКТЕ\n";
        std::cout << "  4. ВЫХОД\n";
        std::cout << "\n";
        std::cout << "Выберите пункт меню: ";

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
                std::cout << "\nСпасибо за игру!\n";
                std::cout << "До новых встреч!\n";
                running = false;
                break;

            default:
                if (choice == -1)
                {
                    running = false;
                }
                else
                {
                    std::cout << "\nНеверный выбор. "
                              << "Введите число от 1 до 4.\n";
                }
                break;
        }
    }
}

// Правила игры
void showRules()
{
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "              ПРАВИЛА ИГРЫ\n";
    std::cout << "========================================\n";

    std::cout << "\nВ игре вас ждут пять испытаний:\n\n";

    std::cout << "1. ПАМЯТЬ — запоминайте последовательности чисел.\n";
    std::cout << "2. ВНИМАНИЕ — находите и считайте символы.\n";
    std::cout << "3. ЛОГИКА — продолжайте числовые последовательности.\n";
    std::cout << "4. МАТЕМАТИКА — решайте математические примеры.\n";
    std::cout << "5. ЗАКОНОМЕРНОСТИ — находите пропущенные символы.\n";

    std::cout << "\nСистема начисления баллов:\n";
    std::cout << "- В каждом испытании пять заданий.\n";
    std::cout << "- За каждый правильный ответ начисляется 20 баллов.\n";
    std::cout << "- Максимум за одно испытание — 100 баллов.\n";
    std::cout << "- Максимальный общий результат — 500 баллов.\n";

    pauseForEnter();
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
