#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>
#include "TextFunctions.h"
#include <stdexcept> // for std::invalid_argument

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
        return std::stod(input);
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
        return std::stoi(input);
    }
    catch (...) {
        std::cout << "That's not a valid number, using default.\n";
        return defaultValue;
    }
}

// Enter = Yes
std::string readConfirmation(const std::string& prompt)
{
    std::string input = readLine(prompt);
    if (input.empty()) {
        return "y";
    }
    return input;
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

double calculate(int a, double b, double c, double d = 4.0) { // THE CALCULATIONS
	if (a == 1) { // basically saying "if this is classic mode do this"
		return b * 6.0 / c; // for example a BPM of 125 and Ticks Per Row of 6 would be 125 * 6 / 6 = 125
    }
	else if (a == 2) { // basically saying "if this is modern mode do this"
		return b * 4.0 / c; // for example a BPM of 125 and Rows Per Beat of 4 would be 125 * 4 / 4 = 125
    }
	else if (a == 3) { // basically saying "if this is alternative mode do this"
		return b * 15.0 * 4.0 / c / d; // for example a BPM of 125, Ticks Per Row of 6 and Rows Per Beat of 4 would be 125 * 15 * 4 / 6 / 4 = 125 * 15 / 6 = 312.5
    }
    std::cerr << "Error: Invalid mode selected.\n"; // throw error
    throw std::invalid_argument("Invalid mode selected in calculate()"); // throw invalid argument
}

int main()
{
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
        double bpm = readDoubleWithDefault("Please enter the BPM (default: 125 - just press Enter for 125):\n> ", 125.0);
        std::cout << "You entered: " << formatDouble(bpm) << " BPM. Is that right? (Enter = Yes)\n";

        std::string confirmation = readConfirmation("(Y/N) > ");

        if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
        {
            int ticksPerRow = readIntWithDefault("Great! Now enter the Ticks Per Row (default: 6 - just press Enter for 6).\n> ", 6);
            std::cout << "You entered: " << ticksPerRow << " Ticks Per Row. Is that right? (Enter = Yes)\n";

            std::string confirmation2 = readConfirmation("(Y/N) > ");

            if (to_lower(confirmation2) == "yes" || to_lower(confirmation2) == "y")
            {
                if (ticksPerRow == 0) {
                    std::cout << "Ticks Per Row can't be 0!\n";
                    return 0;
                }
                std::cout << "Great! Now processing the calculation...\n";
                double finalBPM = calculate(1, bpm, ticksPerRow);
                std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
                std::cout << "Thank you for using the Tracker Music Calculator!\n";
                return 0;
            }
            else
            {
                std::cout << "Please restart the program and enter the correct Ticks Per Row.\n";
            }
        }
        else
        {
            std::cout << "Please restart the program and enter the correct BPM.\n";
        }
    }
    else if (mode == 2)
    {
        std::cout << "Modern mode selected.\n";
        double bpm = readDoubleWithDefault("Please enter the BPM (default: 125 - just press Enter for 125):\n> ", 125.0);
        std::cout << "You entered: " << formatDouble(bpm) << " BPM. Is that right? (Enter = Yes)\n";

        std::string confirmation = readConfirmation("(Y/N) > ");

        if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
        {
            int rowsPerBeat = readIntWithDefault("Great! Now enter the Rows Per Beat (default: 4 - just press Enter for 4).\n> ", 4);
            std::cout << "You entered: " << rowsPerBeat << " Rows Per Beat. Is that right? (Enter = Yes)\n";

            std::string confirmation2 = readConfirmation("(Y/N) > ");

            if (to_lower(confirmation2) == "yes" || to_lower(confirmation2) == "y")
            {
                if (rowsPerBeat == 0) {
                    std::cout << "Rows Per Beat can't be 0!\n";
                    return 0;
                }
                std::cout << "Great! Now processing the calculation...\n";
                double finalBPM = calculate(2, bpm, rowsPerBeat);
                std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
                std::cout << "Thank you for using the Tracker Music Calculator!\n";
                return 0;
            }
            else
            {
                std::cout << "Please restart the program and enter the correct Rows Per Beat.\n";
            }
        }
        else
        {
            std::cout << "Please restart the program and enter the correct BPM.\n";
        }
    }
    else if (mode == 3)
    {
        if (enableAlternativeTempo) {
            std::cout << "Alternative mode selected (WARNING! EXPERIMENTAL!).\n";
            double bpm = readDoubleWithDefault("Please enter the BPM (default: 125 - just press Enter for 125):\n> ", 125.0);
            std::cout << "You entered: " << formatDouble(bpm) << " BPM. Is that right? (Enter = Yes)\n";

            std::string confirmation = readConfirmation("(Y/N) > ");

            if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
            {
                int ticksPerRow = readIntWithDefault("Great! Now enter the Ticks Per Row (default: 6 - just press Enter for 6).\n> ", 6);
                std::cout << "You entered: " << ticksPerRow << " Ticks Per Row. Is that right? (Enter = Yes)\n";

                std::string confirmation2 = readConfirmation("(Y/N) > ");

                if (to_lower(confirmation2) == "yes" || to_lower(confirmation2) == "y")
                {
                    int rowsPerBeat = readIntWithDefault("Great! Now enter the Rows Per Beat (RPB, default: 4 - just press Enter for 4).\n> ", 4);
                    std::cout << "You entered: " << rowsPerBeat << " Rows Per Beat. Is that right? (Enter = Yes)\n";

                    std::string confirmation3 = readConfirmation("(Y/N) > ");

                    if (to_lower(confirmation3) == "yes" || to_lower(confirmation3) == "y")
                    {
                        if (ticksPerRow == 0 || rowsPerBeat == 0) {
                            std::cout << "Ticks / Rows can't be 0!\n";
                            return 0;
                        }

                        std::cout << "Great! Now processing the calculation...\n";
                        double finalBPM = calculate(3, bpm, ticksPerRow, rowsPerBeat);
                        std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
                        std::cout << "Thank you for using the Tracker Music Calculator!\n";
                        return 0;
                    }
                    else
                    {
                        std::cout << "Please restart the program and enter the correct Rows Per Beat.\n";
                    }
                }
                else
                {
                    std::cout << "Please restart the program and enter the correct Ticks Per Row.\n";
                }
            }
            else
            {
                std::cout << "Please restart the program and enter the correct BPM.\n";
            }
        }
        else {
            std::cout << "Why did you peek inside the code!?\n";
        }
    }
    else
    {
        std::cout << "Invalid selection. Please restart the calculator and select a valid mode.\n";
    }
    return 0;
}
