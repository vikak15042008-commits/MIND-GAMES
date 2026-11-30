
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

// Ввод строки с ограничением по времени и обратным отсчётом
bool readLineWithTimeout(std::string& answer, int seconds)
{
    answer.clear();

    const auto start = std::chrono::steady_clock::now();
    int previousRemaining = -1;

    while (true)
    {
        auto elapsed =
            std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::steady_clock::now() - start
            ).count();

        int remaining = seconds - static_cast<int>(elapsed);

        if (remaining <= 0)
        {
            break;
        }

        if (remaining != previousRemaining)
        {
            std::cout << "\rОсталось времени: "
                      << remaining << " сек. "
                      << std::flush;

            previousRemaining = remaining;
        }

        if (_kbhit())
        {
            int key = _getch();

            if (key == '\r')
            {
                std::cout << "\n";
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
