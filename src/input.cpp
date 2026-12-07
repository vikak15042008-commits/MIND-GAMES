
#include "../include/game.h"

#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <limits>
#include <exception>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#endif

#ifndef _WIN32

// Временно переключает терминал в режим посимвольного ввода
class TerminalMode
{
private:
    termios oldSettings{};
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

// Проверяет, нажата ли клавиша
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

// Считывает одну клавишу
int readKey()
{
    unsigned char key;

    if (read(STDIN_FILENO, &key, 1) == 1)
    {
        return key;
    }

    return -1;
}
// Проверяет, является ли нажатие самостоятельным Esc
bool isEscapeKey()
{
    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    // Даём терминалу время передать продолжение специальной клавиши
    timeval timeout{};
    timeout.tv_usec = 50000;

    int result = select(
        STDIN_FILENO + 1,
        &set,
        nullptr,
        nullptr,
        &timeout
    );

    // Если продолжения нет, это обычный Esc
    if (result <= 0)
    {
        return true;
    }

    int nextKey = readKey();

    // Стрелки и другие специальные клавиши начинаются с этих символов
    if (nextKey == '[' || nextKey == 'O')
    {
        return false;
    }

    return true;
}

#endif

namespace
{
    // Проверяет наличие нажатой клавиши
    bool isKeyPressed()
    {
#ifdef _WIN32
        return _kbhit() != 0;
#else
        return keyAvailable();
#endif
    }

    // Получает код нажатой клавиши
    int getKey()
    {
#ifdef _WIN32
        int key = _getch();

        // Пропускаем специальные клавиши
        if (key == 0 || key == 224)
        {
            _getch();
            return -1;
        }

        return key;
#else
        return readKey();
#endif
    }

    // Универсальный посимвольный ввод
    InputStatus readInput(
        std::string& answer,
        int seconds,
        long long* elapsedSeconds,
        bool useTimer,
        bool allowText
    )
    {
        answer.clear();

#ifndef _WIN32
        TerminalMode terminal;

        if (!terminal.isActive())
        {
            std::cout << "Ошибка настройки терминала.\n";
            return InputStatus::Cancelled;
        }
#endif

        const auto start = std::chrono::steady_clock::now();
        int previousRemaining = -1;

        while (true)
        {
            auto now = std::chrono::steady_clock::now();

            auto elapsedMilliseconds =
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    now - start
                ).count();

            if (useTimer)
            {
                int elapsed = static_cast<int>(
                    elapsedMilliseconds / 1000
                );

                int remaining = seconds - elapsed;

                if (remaining <= 0)
                {
                    if (elapsedSeconds != nullptr)
                    {
                        *elapsedSeconds = seconds;
                    }

                    std::cout << "\rОсталось времени: 0 сек.   \n";
                    std::cout << "Время вышло!\n";

                    return InputStatus::Timeout;
                }

                if (remaining != previousRemaining)
                {
                    std::cout << "\rОсталось времени: "
                              << remaining << " сек.   "
                              << std::flush;

                    previousRemaining = remaining;
                }
            }

            if (isKeyPressed())
            {
                int key = getKey();

                if (key == -1)
                {
                    continue;
                }

                // Esc — отмена
                if (key == 27)
                {
                #ifdef _WIN32
                    std::cout << "\n";
                    return InputStatus::Cancelled;
                #else
                    if (isEscapeKey())
                    {
                        std::cout << "\n";
                        return InputStatus::Cancelled;
                    }

                    continue;
                #endif
                }

                // Enter — завершение ввода
                if (key == '\r' || key == '\n')
                {
                    if (elapsedSeconds != nullptr)
                    {
                        *elapsedSeconds =
                            elapsedMilliseconds / 1000;
                    }

                    std::cout << "\n";
                    return InputStatus::Completed;
                }

                // Backspace — удаление символа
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
                    if (allowText)
                    {
                        answer += static_cast<char>(key);

                        std::cout << static_cast<char>(key)
                                  << std::flush;
                    }
                    else if (
                        (key >= '0' && key <= '9') ||
                        (key == '-' && answer.empty())
                    )
                    {
                        answer += static_cast<char>(key);

                        std::cout << static_cast<char>(key)
                                  << std::flush;
                    }
                }
            }

            std::this_thread::sleep_for(
                std::chrono::milliseconds(20)
            );
        }
    }
}

// Ввод числа без ограничения по времени
InputStatus readNumber(int& number)
{
    while (true)
    {
        std::string answer;

        InputStatus status = readInput(
            answer,
            0,
            nullptr,
            false,
            false
        );

        if (status == InputStatus::Cancelled)
        {
            return status;
        }

        if (answer.empty() || answer == "-")
        {
            std::cout << "Введите корректное число: ";
            continue;
        }

        try
        {
            size_t position = 0;
            int value = std::stoi(answer, &position);

            if (position == answer.size())
            {
                number = value;
                return InputStatus::Completed;
            }
        }
        catch (const std::exception&)
        {
            // Число не помещается в int
        }

        std::cout << "Введите корректное число: ";
    }
}

// Ввод строки с ограничением по времени
InputStatus readLineWithTimeout(
    std::string& answer,
    int seconds,
    long long* elapsedSeconds
)
{
    return readInput(
        answer,
        seconds,
        elapsedSeconds,
        true,
        true
    );
}

// Ожидание Enter с ограничением по времени
InputStatus waitForEnterWithTimeout(int seconds)
{
    std::string unused;

    return readInput(
        unused,
        seconds,
        nullptr,
        true,
        false
    );
}
// Ожидание Enter без ограничения по времени
InputStatus waitForEnter()
{
    std::string unused;

    return readInput(
        unused,
        0,
        nullptr,
        false,
        false
    );
}