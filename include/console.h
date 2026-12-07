
#ifndef CONSOLE_H
#define CONSOLE_H

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace Console
{
    // Цвета текста
    constexpr const char* reset = "\x1b[0m";
    constexpr const char* cyan = "\x1b[96m";
    constexpr const char* blue = "\x1b[94m";
    constexpr const char* purple = "\x1b[95m";
    constexpr const char* gold = "\x1b[93m";
    constexpr const char* green = "\x1b[92m";
    constexpr const char* red = "\x1b[91m";
    constexpr const char* white = "\x1b[97m";
    constexpr const char* gray = "\x1b[90m";
    constexpr const char* bold = "\x1b[1m";

    // Включение поддержки цветов в Windows
    inline void enableColors()
    {
#ifdef _WIN32
        HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);

        DWORD mode = 0;
        if (GetConsoleMode(output, &mode))
        {
            SetConsoleMode(
                output,
                mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
            );
        }
#endif
    }

    // Очистка экрана и истории прокрутки
    inline void clearScreen()
    {
        std::cout << "\x1b[2J\x1b[3J\x1b[H" << std::flush;
    }
}

#endif
