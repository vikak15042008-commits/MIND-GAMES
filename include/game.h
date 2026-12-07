
#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <string>

// Результаты игрока
struct GameResults {
    std::string playerName;

    int memoryScore = 0;
    int attentionScore = 0;
    int logicScore = 0;
    int mathScore = 0;
    int patternScore = 0;

    int totalScore = 0;
};

// Результат ввода
enum class InputStatus
{
    Completed,
    Timeout,
    Cancelled
};

// Ввод числа без ограничения по времени
InputStatus readNumber(int& number);

// Ввод строки с ограничением по времени
InputStatus readLineWithTimeout(
    std::string& answer,
    int seconds,
    long long* elapsedSeconds = nullptr
);

// Ожидание Enter с ограничением по времени
InputStatus waitForEnterWithTimeout(int seconds);
// Ожидание Enter без ограничения по времени
InputStatus waitForEnter();

// Главное меню
void showMenu();
void showRules();
void showAbout();

// Игровые испытания
int playMemory();
int playAttention();
int playLogic();
int playMath();
int playPattern();

// Итоговые результаты
void calculateResults(GameResults& results);
void showResults(const GameResults& results);

#endif