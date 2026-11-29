
#include "../include/game.h"

#include <limits>
#include <random>
#include <vector>

// Вспомогательная функция для чтения числа
namespace
{
    int readNumber()
    {
        int number;

        while (!(std::cin >> number))
        {
            std::cout << "Введите корректное число: ";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
        }

        return number;
    }
}

// Испытание «Память»
int playMemory()
{
    std::cout << "\n====================================\n";
    std::cout << "               ПАМЯТЬ\n";
    std::cout << "====================================\n";

    std::cout << "Запоминайте последовательности чисел.\n";
    std::cout << "Сначала вы увидите числа, затем должны будете их повторить.\n";
    std::cout << "Всего 5 раундов. За каждый правильный ответ — 20 баллов.\n";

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

        std::cout << "\nРаунд " << round << " из 5\n";
        std::cout << "Запомните последовательность:\n\n";

        for (int number : sequence)
        {
            std::cout << number << " ";
        }

        std::cout << "\n\nНажмите Enter, чтобы скрыть последовательность.";

        if (round == 1)
        {
            std::cin.get();
        }
        else
        {
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cin.get();
        }

        // Очищаем экран, чтобы скрыть последовательность
        for (int i = 0; i < 30; ++i)
        {
            std::cout << '\n';
        }

        std::cout << "Введите " << sequenceLength
                  << " чисел в правильном порядке:\n";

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
            std::cout << "Правильно! +20 баллов\n";
            score += 20;
        }
        else
        {
            std::cout << "Неправильно. +0 баллов\n";
            std::cout << "Правильная последовательность: ";

            for (int number : sequence)
            {
                std::cout << number << " ";
            }

            std::cout << '\n';
        }

        std::cout << "Текущий результат: " << score << "/100 баллов\n";
    }

    std::cout << "\nИспытание «ПАМЯТЬ» завершено!\n";
    std::cout << "Ваш результат: " << score << "/100 баллов\n";

    return score;
}
