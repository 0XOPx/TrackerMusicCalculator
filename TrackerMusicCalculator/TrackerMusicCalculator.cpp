#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include "TextFunctions.h"

// Remembers what YOU used: '.' or ','
// Default is '.'
char decimalSep = '.';

bool enableAlternativeTempo = true;

// Reads a number that can use , OR .
// And remembers which one you used for the output
double readDouble(const std::string& prompt)
{
    while (true)
    {
        std::string input;
        std::cout << prompt;
        std::cin >> input;

        // Remember separator for output
        if (input.find(',') != std::string::npos) {
            decimalSep = ',';
        }
        else if (input.find('.') != std::string::npos) {
            decimalSep = '.';
        }

        // Polish comma -> C++ dot for calculation
        for (char& c : input) {
            if (c == ',') c = '.';
        }

        try {
            return std::stod(input);
        }
        catch (...) {
            std::cout << "That's not a valid number, try again.\n";
            std::cin.clear();
        }
    }
}

// Formats a double using YOUR separator
std::string formatDouble(double value)
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    std::string s = out.str();

    // out always gives "132.69", swap to "132,69" if you used comma
    if (decimalSep == ',') {
        for (char& c : s) {
            if (c == '.') c = ',';
        }
    }
    return s;
}

void calculate(int a, double b, double c, double d = 4) { 
    if (a=1) {
        return b*6/c
    }
    else if (a=2) { 
        return b*4/c
    }
    // EXPERIMANTAL! Alternative mode
    else if (a=3) {
        return b*15*4/c/d
    }
}
int main()
{
    std::cout << "Welcome to the Tracker Music Calculator!\n";
    std::cout << "Select a mode:\n";
    std::cout << "1. Classic\n";
    std::cout << "2. Modern\n";
    if (enableAlternativeTempo = true) {
        std::cout << "3. Alternative (EXPERIMENTAL)\n";
    }
    int mode;
    std::cout << "(1/2) > ";
    std::cin >> mode;

    if (mode == 1)
    {
        std::cout << "Classic mode selected.\n";
        double bpm = readDouble("Please enter the BPM (Beats Per Minute, supports fractional values, MPTM only.):\n> ");
        std::cout << "You entered: " << formatDouble(bpm) << " BPM. Is that right?\n";

        std::string confirmation;
        std::cout << "(Y/N) > ";
        std::cin >> confirmation;

        if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
        {
            double rowsPerBeat = readdouble("Great! Now enter the Rows Per Beat.\n> ");
            std::cout << "Great! Now enter the Ticks Per Row.\n> ";
            std::cin >> ticksPerRow;
            std::cout << "You entered: " << ticksPerRow << " Ticks Per Row. Is that right?\n";

            std::string confirmation2;
            std::cout << "(Y/N) > ";
            std::cin >> confirmation2;

            if (to_lower(confirmation2) == "yes" || to_lower(confirmation2) == "y")
            {
                if (ticksPerRow == 0) {
                    std::cout << "Ticks Per Row can't be 0!\n";
                    return 0;
                }
                std::cout << "Great! Now processing the calculation...\n";
                calculate(1, bpm, ticksPerRow)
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
        double bpm = readDouble("Please enter the BPM (Beats Per Minute, supports fractional values, MPTM only.):\n> ");
        std::cout << "You entered: " << formatDouble(bpm) << " BPM. Is that right?\n";

        std::string confirmation;
        std::cout << "(Y/N) > ";
        std::cin >> confirmation;

        if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
        {
            double rowsPerBeat = readdouble("Great! Now enter the Rows Per Beat.\n> ");
            std::cin >> rowsPerBeat;
            std::cout << "You entered: " << rowsPerBeat << " Rows Per Beat. Is that right?\n";

            std::string confirmation2;
            std::cout << "(Y/N) > ";
            std::cin >> confirmation2;

            if (to_lower(confirmation2) == "yes" || to_lower(confirmation2) == "y")
            {
                if (rowsPerBeat == 0) {
                    std::cout << "Rows Per Beat can't be 0!\n";
                    return 0;
                }
                std::cout << "Great! Now processing the calculation...\n";
                calculate(2, bpm, rowsPerBeat)
                std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
                std::cout << "Thank you for using the Tracker Music Calculator!\n";
                return 0;
            }
            else if (to_lower(confirmation2) == "no" || to_lower(confirmation2) == "n")
            {
                std::cout << "Please restart the program and enter the correct Rows Per Beat.\n";
            }
            else { 
                std::cout << "This is not a option!\n";
            }
        }
        else if (to_lower(confirmation) == "no" || to_lower(confirmation) == "n")
        {
            std::cout << "Please restart the program and enter the correct BPM.\n";
        }
        else { 
            std::cout << "This is not a option!\n";
        }
    }
    else if (mode == 3)
    {
        if (enableAlternativeTempo=true) {
            std::cout << "Alternative mode selected (WARNING! EXPERIMENTAL!).\n";
            double bpm = readDouble("Please enter the BPM (Beats Per Minute, supports fractional values, MPTM only.):\n> ");
            std::cout << "You entered: " << formatDouble(bpm) << " BPM. Is that right?\n";
    
            std::string confirmation;
            std::cout << "(Y/N) > ";
            std::cin >> confirmation;
    
            if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
            {
                double rowsPerBeat = readdouble("Great! Now enter the Rows Per Beat.\n> ");
                std::cin >> rowsPerBeat;
                std::cout << "You entered: " << rowsPerBeat << " Rows Per Beat. Is that right?\n";
    
                std::string confirmation2;
                std::cout << "(Y/N) > ";
                std::cin >> confirmation2;
    
                if (to_lower(confirmation2) == "yes" || to_lower(confirmation2) == "y")
                {
                    if (rowsPerBeat == 0) {
                        std::cout << "Rows Per Beat can't be 0!\n";
                        return 0;
                    }
                    /*
                    std::cout << "Great! Now processing the calculation...\n";
                    nothing
                    std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
                    std::cout << "Thank you for using the Tracker Music Calculator!\n";
                    return 0;
                    */
                    int rowsPerBeat = readDouble("Please enter the RPB (Rows Per Beat, default: 4)):\n> ");
                    std::cout << "You entered: " << formatDouble(rowsPerBeat) << " BPM. Is that right?\n";
                    std::cin >> confirmation3;
                    if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
                    {
                        std::cout << "Great! Now processing the calculation...\n";
                        calculate(3, bpm, rowsPerBeat, rowsPerBeat);
                        std::cout << "Final BPM: " << formatDouble(finalBPM) << "\n";
                        std::cout << "Thank you for using the Tracker Music Calculator!\n";
                        return 0;
                    }
                else if (to_lower(confirmation2) == "no" || to_lower(confirmation2) == "n")
                {
                    std::cout << "Please restart the program and enter the correct Rows Per Beat.\n";
                }
                else { 
                    std::cout << "This is not a option!\n";
                }
            }
            else if (to_lower(confirmation) == "no" || to_lower(confirmation) == "n")
            {
                std::cout << "Please restart the program and enter the correct BPM.\n";
            }
            else { 
                std::cout << "This is not a option!\n";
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
