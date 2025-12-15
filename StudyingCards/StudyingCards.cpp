// StudyingCards.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <locale>
#include <codecvt>
#include <string>
#include<vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <io.h>
#include <fcntl.h>

int main()
{
	// Setting to input/output UTF8
	int modeoutput = _setmode(_fileno(stdout), _O_U8TEXT);
	int modeinput = _setmode(_fileno(stdin), _O_U8TEXT);
	
	// Track pattern of separation
	int tracker = 0;
	
	// Levels
	int loop = 1;

	// Jumpers
	int jump = 0;
	
	// Keeping score variables
	int count = 0;
	int score = 0;

	// Introduce file directory
	std::string directory = "C:\\Users\\octav\\source\\repos\\StudyingCards\\quiz.txt";
	std::wifstream questions(directory);
	
	// Help to interpret UTF8
	questions.imbue(std::locale(std::locale(), new std::codecvt_utf8<wchar_t>));
	
	// Data allocation
	std::wstring line;
	std::vector<std::wstring> inquires;
	std::vector<std::vector<std::wstring>> options;
	std::vector<std::wstring> buffer;

	// Checking file 
	if (!questions.is_open()) {
		std::cerr << "Notification: Could not open file at path: " << directory << std::endl;
		return 1;
	}
	
	// First Reading of the file 
	while (std::getline(questions, line)) {

		// Empty line outline limits of question 
		if (line.empty()) {
			// Restart value of tracker
			tracker = 0;
			options.push_back(buffer);
			buffer.clear();
			continue;
		}

		// First line is detected by tracker
		if (tracker == 0) {
			inquires.push_back(line);
			tracker++;
		}
		else {
			buffer.push_back(line);
			tracker++;
		}

		// Checking excess options (A - Z)
		if (tracker > 25) {
			std::cerr << "Notification: Options exceed design " << std::endl;
			questions.close();
			return 0;
		}

	}

	questions.close();

	// Checking file pattern
	if (inquires.size() != options.size()) {
		std::cerr << "Notification: Mismatch in format " << std::endl;
		return 0;
	}
	else {
		while(loop){
			system("CLS");

			// Display menu options
			std::wcout << std::endl;
			std::wcout << "Flashcards Helper" << std::endl;
			std::wcout << std::endl;
			std::wcout << "Commands: " << std::endl;
			std::wcout << "A. Sequential mode all" << std::endl;
			std::wcout << "A#. Sequential mode within a range" << std::endl;
			std::wcout << "B. Shuffle mode all" << std::endl;
			std::wcout << "B#. Shuffle mode within a range" << std::endl;
			std::wcout << "C. Reset score" << std::endl;
			std::wcout << std::endl;
			std::wcout << "Exit: TAB + ENTER" << std::endl;
			std::wcout << "Quantity of questions: " << inquires.size() << std::endl;
			std::wcout << "Score: " << score << "/" << count << std::endl;
			std::wcout << std::endl;

			// Command variable
			std::wstring command;
			while (command != L"A#" && command != L"A" && command != L"B#" && command != L"B" && command != L"C" && command != L"\t") {
				// Hints
				std::wcout << "Introduce a command to proceed: ";

				// Catch command
				std::getline(std::wcin, command);

				// Inform mismatch
				if (command != L"A#" && command != L"A" && command != L"B#" && command != L"B" && command != L"C" && command != L"\t") {
					std::wcout << "Notification: command not found" << std::endl;
				}
			}

			// Return to directory entry
			if (command == L"\t") {
				break;
			}

			// Predisposition for range by user
			int start = 0;
			int end = inquires.size();

			if (command == L"A#" || command == L"B#") {
				std::wstring temp_start;

				while (true) {
					std::wcout << "Introduce lower range: ";
					std::getline(std::wcin, temp_start);

					if (temp_start == L"\t") {
						jump = 1;
						break;
					}

					try {
						start = std::stoi(temp_start) - 1;

						if (start == -1) {
							std::wcout << "Notification: value is 0" << std::endl;
							continue;
						}

						if (start < -1) {
							std::wcout << "Notification: value is negative" << std::endl;
							continue;
						}

						if (start >= inquires.size()) {
							std::wcout << "Notification: value is out of range" << std::endl;
							continue;
						}

						break;
					}
					catch (const std::invalid_argument& e) {
						std::wcerr << "Notification: value is not a number " << std::endl;
					}
					catch (const std::out_of_range& e) {
						std::wcerr << "Notification: value out of memory" << std::endl;
					}
					
				}

				if (jump == 1) {
					jump = 0;
					continue;
				}

				std::wstring temp_end;

				while (true && start + 1 != inquires.size()) {
					std::wcout << "Introduce upper range: ";
					std::getline(std::wcin, temp_end);

					if (temp_end == L"\t") {
						jump = 1;
						break;
					}

					try {
						end = std::stoi(temp_end);

						if (end > inquires.size()) {
							std::wcout << "Notification: value is out of range" << std::endl;
							continue;
						}

						if (end <= start) {
							std::wcout << "Notification: range is not feasable" << std::endl;
							continue;
						}

						break;
					}
					catch (const std::invalid_argument& e) {
						std::wcerr << "Notification: value is not a number " << std::endl;
					}
					catch (const std::out_of_range& e) {
						std::wcerr << "Notification: value out of memory" << std::endl;
					}
				}

				if (jump == 1) {
					jump = 0;
					continue;
				}

			}

			if (command == L"C") {
				score = 0;
				count = 0;
				continue;
			}

			// Trimm of vector
			std::vector<std::wstring> temp_inquires(inquires.begin() + start, inquires.begin() + end);
			std::vector<std::vector<std::wstring>> temp_options(options.begin() + start, options.begin() + end);

			// Reverse in order to use pop_back()
			std::reverse(temp_inquires.begin(), temp_inquires.end());
			std::reverse(temp_options.begin(), temp_options.end());

			// Commands variables for menu
			int random = 0;

			if (command == L"B" || command == L"B#") {
				random = 1;
			}

			// Seed for randomness
			srand(std::time(nullptr));

			// Cycle of questions
			while (temp_inquires.size() > 0) {
				system("CLS");

				// Selecting random element and then swapping to the end
				if (temp_inquires.size() > 1 && random) {
					int rand_itr = std::rand() % (temp_inquires.size() - 1) + 0;
					std::swap(temp_inquires[rand_itr], temp_inquires[temp_inquires.size() - 1]);
					std::swap(temp_options[rand_itr], temp_options[temp_inquires.size() - 1]);
				}

				// Showing selected question
				if (temp_inquires.size() > 0) {

					// Data structure for input and answer position
					std::wstring comment;
					std::vector<int> answers;

					// Rearrange of options
					std::vector<std::wstring> catcher = temp_options[temp_inquires.size() - 1];
					std::random_shuffle(catcher.begin(), catcher.end());

					// Display of question
					std::wcout << std::endl;
					std::wcout << temp_inquires[temp_inquires.size() - 1] << std::endl;
					std::wcout << std::endl;


					// Displaying options
					for (int i = 0; i < temp_options[temp_inquires.size() - 1].size(); i++) {

						if (catcher[i][0] != '~') {
							std::wcout << static_cast<char>(65 + i) << ". " << catcher[i] << std::endl;
						}
						else {
							std::wcout << static_cast<char>(65 + i) << ". " << catcher[i].substr(1, catcher[i].size() - 1) << std::endl;
							answers.push_back(i);
						}
					}

					// Displaying inputs commands
					std::wcout << std::endl;
					std::wcout << "Return: TAB + ENTER" << std::endl;
					std::wcout << "Answer format: ABC " << std::endl;
					std::wcout << "Score: " << score << "/" << count << std::endl;
					std::wcout << std::endl;
					std::wcout << "Enter answers: ";
					std::getline(std::wcin, comment);

					if (comment == L"\t") {
						break;
					}

					// filtered answer variable
					std::wstring filter;

					// Interpreted answer
					for (int i = 0; i < comment.size(); i++) {

						// Ignore everthing that is not a letter
						if ((int)comment[i] > 64 && (int)comment[i] < 91) {
							filter = filter + comment[i];
						}

						// Lowercase to Uppercase
						if ((int)comment[i] > 96 && (int)comment[i] < 123) {
							wchar_t upper = static_cast<char>((int)comment[i] - 32);
							filter = filter + upper;
						}
					}

					// Sort the filtered answer
					std::sort(filter.begin(), filter.end());

					// Checking variables
					int check = 1;
					std::wstring correct;

					// Checking of answer logic
					if (answers.size() > filter.size()) {
						check = 0;

						// Special case for empty answers
						for (int i = 0; i < answers.size(); i++) {
							correct = correct + static_cast<wchar_t>(65 + answers[i]);
						}

					}
					else {

						// Comparing character by character 
						for (int i = 0; i < answers.size(); i++) {
							correct = correct + static_cast<wchar_t>(65 + answers[i]);
							if (static_cast<char>(65 + answers[i]) != filter[i]) {
								check = 0;
							}
						}
					}

					// Veredict 
					if (check) {
						count++;
						score++;
						std::wcout << "Answer is correct: " << filter.substr(0, std::min(filter.size(), answers.size())) << std::endl;
						std::wcout << "(" << score << "/" << count << ")" << std::endl;
					}
					else {
						count++;
						std::wcout << "Correct answer is: " << correct << std::endl;
						std::wcout << "(" << score << "/" << count << ")" << std::endl;
					}


					// Taking out questions from memory
					temp_inquires.pop_back();
					temp_options.pop_back();

					// Pause to see answer 
					std::wcin.clear();
					std::wcin.ignore(INT_MAX, '\n');

				}
			}
		}

	}
	
	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
