#include <iostream>
#include <string>
#include <iomanip> // for setprecision
#include "TextFunctions.h"

// Helper: let Polish users type 132,69
double readDoublePolish(const std::string& prompt)
{
    std::string input;
    std::cout << prompt;
    std::cin >> input;

    for (char& c : input) {
        if (c == ',') c = '.';
    }
    return std::stod(input);
}

int main()
{
    std::cout << "Welcome to the Tracker Music Calculator!\n";
    std::cout << "Select a mode:\n";
    std::cout << "1. Classic\n";
    std::cout << "2. Modern\n";
    int mode;
    std::cout << "(1/2) > ";
    std::cin >> mode;

    if (mode == 1)
    {
        double bpm = 0.0;
        std::cout << "Classic mode selected.\n";
        bpm = readDoublePolish("Please enter the BPM (Beats Per Minute, supports fractional values, MPTM only.):\n> ");
        std::cout << "You entered: " << bpm << " BPM. Is that right?\n";

        std::string confirmation;
        std::cout << "(Y/N) > ";
        std::cin >> confirmation;

        if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
        {
            int ticksPerRow = 0; // fixed: was 0.0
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
                double finalBPM = bpm * (6.0 / ticksPerRow); // Classic formula
                std::cout << std::fixed << std::setprecision(2);
                std::cout << "Final BPM: " << finalBPM << "\n";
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
        double bpm = 0.0;
        std::cout << "Modern mode selected.\n";
        bpm = readDoublePolish("Please enter the BPM (Beats Per Minute, supports fractional values, MPTM only.):\n> ");
        std::cout << "You entered: " << bpm << " BPM. Is that right?\n";

        std::string confirmation;
        std::cout << "(Y/N) > ";
        std::cin >> confirmation;

        if (to_lower(confirmation) == "yes" || to_lower(confirmation) == "y")
        {
            int rowsPerBeat = 0; // fixed: was 0.0
            std::cout << "Great! Now enter the Rows Per Beat.\n> ";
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
                double finalBPM = bpm * (4.0 / rowsPerBeat); // Modern formula
                std::cout << std::fixed << std::setprecision(2);
                std::cout << "Final BPM: " << finalBPM << "\n";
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
    else
    {
        std::cout << "Invalid selection. Please restart the program and select a valid mode.\n";
    }
    return 0;
}
