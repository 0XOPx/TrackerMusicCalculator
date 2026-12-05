#include <iostream>
#include <string> // For compatibility with std::string

int main()
{
    // std::cout << "Hello World!\n"; We don't need this!
	std::cout << "Welcome to the Tracker Music Calculator!\n";
	std::cout << "Select a mode:\n";
	std::cout << "1. Classic\n";
	std::cout << "2. Modern\n";
	int mode;
	std::cout << "(Y/N) > ";
	std::cin >> mode;
	if (mode == 1)
	{
		double bpm = 0.0; // Default
		std::cout << "Classic mode selected.\n";
		std::cout << "Please enter the BPM (Beats Per Minute, supports fractional values, MPTM only.):\n";
		std::cout << "> ";
		std::cin >> bpm;
		std::cout << "You entered: " << bpm << " BPM. Is that right?\n";
		std::string confirmation;
		std::cout << "(Y/N) > ";
		std::cin >> confirmation;
		if (confirmation == "yes" || confirmation == "Yes" || confirmation == "y" || confirmation == "Y")
		{
			int ticksPerRow = 0.0; // Default
			std::cout << "Great! Now enter the Ticks Per Row.\n";
			std::cout << "> ";
			std::cin >> ticksPerRow;
			std::cout << "You entered: " << ticksPerRow << " Ticks Per Row. Is that right?\n";
			std::string confirmation2;
			std::cout << "(Y/N) > ";
			std::cin >> confirmation2;
			if (confirmation2 == "yes" || confirmation2 == "Yes" || confirmation2 == "y" || confirmation2 == "Y")
			{
				std::cout << "Great! Now proceesing the calculation...\n";
				// Here goes the calculation...
				double finalBPM = bpm * (6.0 / ticksPerRow); // Classic formula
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
		double bpm = 0.0; // Default
		std::cout << "Modern mode selected.\n";
		std::cout << "Please enter the BPM (Beats Per Minute, supports fractional values, MPTM only.): ";
		std::cout << "> ";
		std::cin >> bpm;
		std::cout << "You entered: " << bpm << " BPM. Is that right?\n";
		std::string confirmation;
		std::cout << "(Y/N) > ";
		std::cin >> confirmation;
		if (confirmation == "yes" || confirmation == "Yes" || confirmation == "y" || confirmation == "Y")
		{
			int rowsPerBeat = 0.0; // Default
			std::cout << "Great! Now enter the Rows Per Beat.\n";
			std::cout << "> ";
			std::cin >> rowsPerBeat;
			std::cout << "You entered: " << rowsPerBeat << " Rows Per Beat. Is that right?\n";
			std::string confirmation2;
			std::cout << "(Y/N) > ";
			std::cin >> confirmation2;
			if (confirmation2 == "yes" || confirmation2 == "Yes" || confirmation2 == "y" || confirmation2 == "Y")
			{
				std::cout << "Great! Now proceesing the calculation...\n";
				// Here goes the calculation...
				double finalBPM = bpm * (4.0 / rowsPerBeat); // Modern formula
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
