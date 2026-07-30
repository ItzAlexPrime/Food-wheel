#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <random>
#include <algorithm>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

void clearScreen() {
    std::cout << "\033[2J\033[1;1H";
}

// ANSI Цвета
namespace Color {
    const std::string Reset      = "\033[0m";
    const std::string Bold       = "\033[1m";
    const std::string Cyan       = "\033[36m";
    const std::string Yellow     = "\033[33m";
    const std::string Green      = "\033[32m";
    const std::string Magenta    = "\033[35m";
    const std::string Red        = "\033[31m";
    const std::string Gray       = "\033[90m";
    const std::string BrightCyan = "\033[96m";
}

// Локализации
struct Loc {
    std::string enterPrompt;
    std::string needMore;
    std::string favPrompt;
    std::string spinning;
    std::string winnerFav;
    std::string winnerNormal;
    std::string exitPrompt;
};

Loc locEN = {
    "Enter item #",
    "Enter at least 4 items to build a square wheel!",
    "Enter your FAVORITE item (or press Enter to skip): ",
    "SPINNING THE SQUARE WHEEL...",
    "BINGO! Your favorite item won: ",
    "Today's result: ",
    "Press Enter to exit..."
};

Loc locRU = {
    "Введи вариант #",
    "Введи хотя бы 4 варианта, чтобы собрать квадратное колесо!",
    "Введи ЛЮБИМОЕ блюдо для подсветки (или Enter чтобы пропустить): ",
    "КВАДРАТНОЕ КОЛЕСО КРУТИТСЯ...",
    "БИНГО! Выпал твой фаворит: ",
    "Сегодня твоё меню: ",
    "Нажми Enter, чтобы выйти..."
};
void draw3DBanner() {
    // FOOD
    std::cout << Color::BrightCyan << Color::Bold <<
    "  ██████╗  ██████╗  ██████╗  ██████╗ \n"
    "  ██╔══██╗██╔═══██╗██╔═══██╗██╔══██╗\n"
    "  ██████╔╝██║   ██║██║   ██║██║  ██║" << Color::Cyan << "█\n" << Color::BrightCyan << Color::Bold <<
    "  ██╔═══╝ ██║   ██║██║   ██║██║  ██║" << Color::Cyan << "██\n" << Color::BrightCyan << Color::Bold <<
    "  ██║     ╚██████╔╝╚██████╔╝██████╔╝" << Color::Cyan << "██\n" << Color::Cyan <<
    "  ╚═╝      ╚═════╝  ╚═════╝ ╚═════╝ ╚█\n" << Color::Reset << "\n";

    // WHEEL
    std::cout << Color::BrightCyan << Color::Bold <<
    "  ██╗  ██╗██╗  ██╗███████╗███████╗██╗     \n"
    "  ██║  ██║██║  ██║██╔════╝██╔════╝██║     \n"
    "  ███████║███████║█████╗  █████╗  ██║     " << Color::Cyan << "█\n" << Color::BrightCyan << Color::Bold <<
    "  ██╔══██║██╔══██║██╔══╝  ██╔══╝  ██║     " << Color::Cyan << "██\n" << Color::BrightCyan << Color::Bold <<
    "  ██║  ██║██║  ██║███████╗███████╗███████╗" << Color::Cyan << "██\n" << Color::Cyan <<
    "  ╚═╝  ╚═╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝╚█\n" << Color::Reset << "\n";

}

// Форматирование длины текста в сетке
std::string padRight(std::string str, size_t length) {
    if (str.length() > length) {
        return str.substr(0, length - 2) + "..";
    }
    while (str.length() < length) {
        str += " ";
    }
    return str;
}

void drawGrid(const std::vector<std::string>& gridItems, int highlightIdx, const std::string& favInput, bool isFinal = false) {
    std::vector<std::string> rendered(8);
    for (int i = 0; i < 8; ++i) {
        std::string padded = padRight(gridItems[i], 12);
        bool isFav = !favInput.empty() && (gridItems[i].find(favInput) != std::string::npos);

        if (i == highlightIdx) {
            if (isFinal) {
                rendered[i] = Color::Green + Color::Bold + "[★ " + padded + "]" + Color::Reset;
            } else {
                rendered[i] = Color::Magenta + Color::Bold + "[► " + padded + "]" + Color::Reset;
            }
        } else {
            if (isFav) {
                rendered[i] = Color::Yellow + "  " + padded + " " + Color::Reset;
            } else {
                rendered[i] = Color::Gray + "  " + padded + " " + Color::Reset;
            }
        }
    }

    std::cout << Color::Cyan << "┌────────────────────────────────────────────────────────┐\n" << Color::Reset;
    std::cout << "│ " << rendered[0] << "  " << rendered[1] << "  " << rendered[2] << " │\n";
    std::cout << "│                                                        │\n";
    std::cout << "│ " << rendered[7] << "      " << Color::Yellow << Color::Bold << "[ FOOD ]" << Color::Reset << "      " << rendered[3] << " │\n";
    std::cout << "│                                                        │\n";
    std::cout << "│ " << rendered[6] << "  " << rendered[5] << "  " << rendered[4] << " │\n";
    std::cout << Color::Cyan << "└────────────────────────────────────────────────────────┘\n" << Color::Reset;
}

int main() {
    setupConsole();
    clearScreen();

    std::cout << Color::Bold << Color::Cyan << "=== FOOD WHEEL ===" << Color::Reset << "\n";
    std::cout << "Type ':r' for Russian (или нажми Enter для English): ";
    
    std::string langChoice;
    std::getline(std::cin, langChoice);

    bool isRussian = (langChoice == ":r" || langChoice == ":ru");
    Loc currentLoc = isRussian ? locRU : locEN;

    std::vector<std::string> foodList;
    int counter = 1;

    clearScreen();
    draw3DBanner();

    while (true) {
        std::cout << Color::Bold << currentLoc.enterPrompt << counter << Color::Reset << " (or ':r' / Enter to finish): ";
        std::string entry;
        std::getline(std::cin, entry);

        if (entry == ":r" || entry == ":ru") {
            isRussian = true;
            currentLoc = locRU;
            clearScreen();
            draw3DBanner();
            std::cout << Color::Green << "Язык изменён на Русский!" << Color::Reset << "\n\n";
            continue;
        }

        if (entry.empty()) {
            if (foodList.size() < 4) {
                std::cout << Color::Red << currentLoc.needMore << Color::Reset << "\n\n";
                continue;
            }
            break;
        }

        foodList.push_back(entry);
        counter++;
    }

    std::cout << "\n" << Color::Yellow << currentLoc.favPrompt << Color::Reset;
    std::string favInput;
    std::getline(std::cin, favInput);

    std::vector<std::string> gridItems(8);
    for (size_t i = 0; i < 8; ++i) {
        gridItems[i] = foodList[i % foodList.size()];
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(35, 50);

    int totalSteps = distrib(gen);
    int currentIndex = 0;
    int delayMs = 40;

    for (int step = 0; step < totalSteps; ++step) {
        clearScreen();
        draw3DBanner();
        std::cout << Color::Yellow << Color::Bold << "  " << currentLoc.spinning << Color::Reset << "\n\n";

        drawGrid(gridItems, currentIndex, favInput, false);

        currentIndex = (currentIndex + 1) % 8;

        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
        if (step > totalSteps - 10) {
            delayMs += 70;
        } else if (step > totalSteps - 20) {
            delayMs += 25;
        }
    }

    int winnerIndex = (currentIndex - 1 + 8) % 8;
    std::string winner = gridItems[winnerIndex];

    clearScreen();
    draw3DBanner();
    std::cout << Color::Green << Color::Bold << "  ✔ DONE!" << Color::Reset << "\n\n";

    drawGrid(gridItems, winnerIndex, favInput, true);

    std::cout << "\n" << Color::Bold << Color::Yellow << "========================================================" << Color::Reset << "\n";
    if (!favInput.empty() && (winner.find(favInput) != std::string::npos)) {
        std::cout << Color::Bold << Color::Green << "   " << currentLoc.winnerFav << winner << "! 🎉" << Color::Reset << "\n";
    } else {
        std::cout << Color::Bold << Color::Cyan << "   " << currentLoc.winnerNormal << winner << "! 🍕" << Color::Reset << "\n";
    }
    std::cout << Color::Bold << Color::Yellow << "========================================================" << Color::Reset << "\n\n";

    std::cout << Color::Gray << currentLoc.exitPrompt << Color::Reset;
    std::string dummy;
    std::getline(std::cin, dummy);

    return 0;
}