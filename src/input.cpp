
#include "../include/game.h"

#include <limits>
#include <conio.h>
#include <chrono>
#include <thread>

// Обычный ввод числа
bool readNumber(int& number)
{
    while (!(std::cin >> number))
    {
        if (std::cin.eof())
        {
            return false;
        }

        std::cout << "Введите корректное число: ";

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    return true;
}

// Ввод строки с ограничением по времени
bool readLineWithTimeout(std::string& answer, int seconds)
{
    answer.clear();

    const auto start = std::chrono::steady_clock::now();
    const auto duration = std::chrono::seconds(seconds);

    std::cout << "У вас " << seconds
              << " секунд. Введите ответ: " << std::flush;

    while (std::chrono::steady_clock::now() - start < duration)
    {
        if (_kbhit())
        {
            int key = _getch();

            if (key == '\r')
            {
                std::cout << '\n';
                return true;
            }

            if (key == '\b')
            {
                if (!answer.empty())
                {
                    answer.pop_back();
                    std::cout << "\b \b" << std::flush;
                }
            }
            else if (key >= 32 && key <= 126)
            {
                answer += static_cast<char>(key);
                std::cout << static_cast<char>(key) << std::flush;
            }
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(20)
        );
    }

    std::cout << "\nВремя вышло!\n";
    return false;
}
