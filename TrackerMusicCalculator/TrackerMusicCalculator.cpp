#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>
#include <stdexcept>
#include "TextFunctions.h"

char decimalSep = '.';
bool enableAlternativeTempo = true;

// --- Helpers: everything is line-based so Enter = default works ---

std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

double readDoubleWithDefault(const std::string& prompt, double defaultValue)
{
    std::string input = readLine(prompt);
    if (input.empty()) {
        return defaultValue;
    }

    if (input.find(',') != std::string::npos) {
        decimalSep = ',';
    }
    else if (input.find('.') != std::string::npos) {
        decimalSep = '.';
    }

    for (char& c : input) {
        if (c == ',') c = '.';
    }

    try {
        size_t pos = 0;
        double value = std::stod(input, &pos);
        if (pos != input.size()) {
            throw std::invalid_argument("trailing characters");
        }
        return value;
    }
    catch (...) {
        std::cout << "That's not a valid number, using default.\n";
        return defaultValue;
    }
}

int readIntWithDefault(const std::string& prompt, int defaultValue)
{
    std::string input = readLine(prompt);
    if (input.empty()) {
        return defaultValue;
    }

    try {
        size_t pos = 0;
        int value = std::stoi(input, &pos);
        if (pos != input.size()) {
            throw std::invalid_argument("trailing characters");
        }
        return value;
    }
    catch (...) {
        std::cout << "That's not a valid number, using default.\n";
        return defaultValue;
    }
}

// Enter = Yes. Loops if you type garbage like "f".
// Returns true = Yes, false = No
bool readConfirmationBool(const std::string& prompt)
{
    while (true) {
        std::string input = readLine(prompt);
        if (input.empty()) {
            return true; // Enter = Yes
        }
        std::string lower = to_lower(input);
        if (lower == "yes" || lower == "y") {
            return true;
        }
        if (lower == "no" || lower == "n") {
            return false;
        }
        std::cout << "Please enter Y or N.\n";
    }
}

std::string formatDouble(double value)
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    std::string s = out.str();
    if (decimalSep == ',') {
        for (char& c : s) {
            if (c == '.') c = ',';
        }
    }
    return s;
}

// Ask BPM + confirmation, loop if user says No
double readBPMWithConfirmation()
{
    while (true) {
        double bpm = readDoubleWithDefault("Please enter the BPM (default: 125 - just press Enter for 125):\n> ", 125.0);
        std::cout << "You entered: " << formatDouble(bpm) << " BPM. Is that right? (Enter = Yes)\n";
        if (readConfirmationBool("(Y/N) > ")) {
            return bpm;
        }
        std::cout << "Okay, let's try again.\n";
    }
}

// Ask for a value + confirmation, re-ask if it's 0 or user says No.
int readNonZeroIntWithConfirmation(const std::string& valuePrompt, int defaultValue, const std::string& valueName)
{
    while (true) {
        int value = readIntWithDefault(valuePrompt, defaultValue);
        std::cout << "You entered: " << value << " " << valueName << ". Is that right? (Enter = Yes)\n";
        if (!readConfirmationBool("(Y/N) > ")) {
            std::cout << "Okay, let's try again.\n";
            continue; // <-- No = re-ask same value, not restart
        }
        if (value == 0) {
            std::cout << valueName << " can't be 0! Try again.\n";
            continue;
        }
        return value;
    }
}

double calculate(int mode, double bpm, double ticksPerRow, double rowsPerBeat = 4.0)
{
    if (mode == 1) { // Classic: BPM * 6 / Ticks Per Row
        return bpm * 6.0 / ticksPerRow;
    }
    else if (mode == 2) { // Modern: BPM * 4 / Rows Per Beat
        return bpm * 4.0 / rowsPerBeat;
    }
    else if (mode == 3) { // Alternative: BPM * 15 * 4 / Ticks / Rows
        return bpm * 15.0 * 4.0 / ticksPerRow / rowsPerBeat;
    }

    throw std::invalid_argument("Invalid mode selected in calculate()");
}

int main()
{
    try {
        std::cout << "Welcome to the Tracker Music Calculator!\n";
        std::cout << "Select a mode:\n";
        std::cout << "1. Classic\n";
        std::cout << "2. Modern\n";
        if (enableAlternativeTempo) {
            std::cout << "3. Alternative (EXPERIMENTAL)\n";
        }

        int mode = readIntWithDefault("(1/2/3 - just press Enter for 1) > ", 1);

        if (mode == 1)
        {
            std::cout << "Classic mode selected.\n";
            double bpm = readBPMWithConfirmation();
            int ticksPerRow = readNonZeroIntWithConfirmation(
                "Great! Now enter the Ticks Per Row (default: 6 - just press Enter for 6).\n> ",
                6, "Ticks Per Row");

            std::cout << "Great! Now processing the calculation...\n";
            double finalBPM = calculate(1, bpm, ticksPerRow);
            std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
            std::cout << "Thank you for using the Tracker Music Calculator!\n";
            return 0;
        }
        else if (mode == 2)
        {
            std::cout << "Modern mode selected.\n";
            double bpm = readBPMWithConfirmation();
            int rowsPerBeat = readNonZeroIntWithConfirmation(
                "Great! Now enter the Rows Per Beat (default: 4 - just press Enter for 4).\n> ",
                4, "Rows Per Beat");

            std::cout << "Great! Now processing the calculation...\n";
            double finalBPM = calculate(2, bpm, rowsPerBeat);
            std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
            std::cout << "Thank you for using the Tracker Music Calculator!\n";
            return 0;
        }
        else if (mode == 3)
        {
            if (enableAlternativeTempo) {
                std::cout << "Alternative mode selected (WARNING! EXPERIMENTAL!).\n";
                double bpm = readBPMWithConfirmation();

                int ticksPerRow = readNonZeroIntWithConfirmation(
                    "Great! Now enter the Ticks Per Row (default: 6 - just press Enter for 6).\n> ",
                    6, "Ticks Per Row");

                int rowsPerBeat = readNonZeroIntWithConfirmation(
                    "Great! Now enter the Rows Per Beat (RPB, default: 4 - just press Enter for 4).\n> ",
                    4, "Rows Per Beat");

                std::cout << "Great! Now processing the calculation...\n";
                double finalBPM = calculate(3, bpm, ticksPerRow, rowsPerBeat);
                std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
                std::cout << "Thank you for using the Tracker Music Calculator!\n";
                return 0;
            }
            else {
                std::cout << "Why did you peek inside the code!?\n";
            }
        }
        else
        {
            throw std::invalid_argument("Invalid mode selected");
        }
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << "\n";
        std::cout << "Invalid selection. Please restart the calculator and select a valid mode.\n";
        return 1;
    }

    return 0;
}
