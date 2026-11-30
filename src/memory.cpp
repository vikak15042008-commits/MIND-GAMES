#include <chrono>
#include <thread>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <sys/select.h>
#endif
#include "../include/game.h"

#include <limits>
#include <random>
#include <vector>

namespace
{
    // Ждёт нажатия ENTER или истечения seconds секунд.
    // Возвращает true, если ENTER нажат; false — если сработал таймаут.
    bool waitForEnterOrTimeout(int seconds)
    {
        auto start = std::chrono::steady_clock::now();

#ifdef _WIN32
        while (true)
        {
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::steady_clock::now() - start).count();
            if (elapsed >= seconds) break;

            std::cout << "\rTime remaining: " << (seconds - elapsed)
                      << "s " << std::flush;

            if (_kbhit())
            {
                int ch = _getch();
                if (ch == '\r' || ch == '\n')
                {
                    std::cout << "\r \r"
                              << std::flush;
                    return true;
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
#else
        termios oldt, newt;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);

        bool pressed = false;
        while (true)
        {
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::steady_clock::now() - start).count();
            if (elapsed >= seconds) break;

            std::cout << "\rTime remaining: " << (seconds - elapsed)
                      << "s " << std::flush;

            fd_set fds;
            FD_ZERO(&fds);
            FD_SET(STDIN_FILENO, &fds);
            timeval tv{0, 50000}; // 50 мс
            if (select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) > 0)
            {
                char c;
                if (read(STDIN_FILENO, &c, 1) == 1 && c == '\n')
                {
                    pressed = true;
                    break;
                }
            }
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        std::cout << "\r \r" << std::flush;
        return pressed;
#endif
        std::cout << "\r \r" << std::flush;
        return false;
    }
}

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

        std::cout << "\n\nУ вас есть 10 секунд, чтобы запомнить последовательность."
                     "Нажмите Enter, когда вы готовы, чтобы скрыть последовательность.\n";

        waitForEnterOrTimeout(10);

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
