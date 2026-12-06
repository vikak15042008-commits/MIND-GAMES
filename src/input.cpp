#include "../include/game.h"

#include <limits>
#include <chrono>
#include <thread>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#endif

#ifndef _WIN32

// Настройка терминала для посимвольного ввода
class TerminalMode
{
private:
    termios oldSettings;
    bool active = false;

public:
    TerminalMode()
    {
        if (tcgetattr(STDIN_FILENO, &oldSettings) == 0)
        {
            termios newSettings = oldSettings;

            newSettings.c_lflag &= ~(ICANON | ECHO);

            newSettings.c_cc[VMIN] = 0;
            newSettings.c_cc[VTIME] = 0;

            if (tcsetattr(STDIN_FILENO, TCSANOW, &newSettings) == 0)
            {
                active = true;
            }
        }
    }

    ~TerminalMode()
    {
        if (active)
        {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
        }
    }

    bool isActive() const
    {
        return active;
    }
};

// Проверка наличия нажатой клавиши
bool keyAvailable()
{
    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    timeval timeout{};
    
    return select(
        STDIN_FILENO + 1,
        &set,
        nullptr,
        nullptr,
        &timeout
    ) > 0;
}

// Получение нажатой клавиши
int readKey()
{
    unsigned char key;

    if (read(STDIN_FILENO, &key, 1) == 1)
    {
        return key;
    }

    return -1;
}

#endif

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

#ifndef _WIN32
    TerminalMode terminal;

    if (!terminal.isActive())
    {
        std::cout << "Ошибка настройки терминала.\n";
        return false;
    }
#endif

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

        bool pressed = false;

#ifdef _WIN32
        pressed = _kbhit();
#else
        pressed = keyAvailable();
#endif

        if (pressed)
        {
            int key;

#ifdef _WIN32
            key = _getch();
#else
            key = readKey();
#endif

            if (key == '\r' || key == '\n')
            {
                std::cout << "\n";
                return true;
            }

            if (key == '\b' || key == 127)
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
