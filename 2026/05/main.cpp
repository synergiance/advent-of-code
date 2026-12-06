#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <map>

#include <Parser.h>
#include <ranges>

using namespace Syn;

enum ButtonType {
	Multiply,
	Divide,
	Octal,
	Backspace,
	Append,
	Replace
};

struct Button {
	ButtonType type;
	int digit;
	int altDigit;
};

struct Work {
	int startingVal;
	int buttonIdx;
};

static std::string malformedMsg = "Malformed button data!";

static Button malformedBtn = {
	Replace,
	-1,
	-1
};

Button processMultiply(std::string &button) {
	if (button.size() != 4) {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	int digit = Parser::GetDigitFromChar(button[2]);
	if (digit == -1) {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	std::cout<<button<< " -> Multiply by "<<digit<<std::endl;

	return {
		Multiply,
		digit,
		0
	};
}

Button processDivide(std::string &button) {
	if (button.size() != 4) {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	int digit = Parser::GetDigitFromChar(button[2]);
	if (digit == -1) {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	std::cout<<button<< " -> Divide by "<<digit<<std::endl;

	return {
		Divide,
		digit,
		0
	};
}

Button processOctal(std::string &button) {
	if (button != "[oct]") {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	std::cout<<button<< " -> Convert to octal\n";

	return {
		Octal,
		0,
		0
	};
}

Button processBackspace(std::string &button) {
	if (button != "[bksp]") {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	std::cout<<button<< " -> Backspace (Delete from end)\n";

	return {
		Backspace,
		0,
		0
	};
}

Button processAppend(std::string &button) {
	if (button.size() != 3) {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	int digit = Parser::GetDigitFromChar(button[1]);
	if (digit == -1) {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	std::cout<<button<< " -> Append "<<digit<<" to the end\n";

	return {
		Append,
		digit,
		0
	};
}

Button processReplace(std::string &button) {
	if (button.size() != 6 || button[3] != '>') {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	int digit = Parser::GetDigitFromChar(button[1]);
	int altDigit = Parser::GetDigitFromChar(button[4]);
	if (digit == -1 || altDigit == -1) {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	std::cout<<button<< " -> Replace all instances of "<<digit<<" with "<<altDigit<<std::endl;

	return {
		Replace,
		digit,
		altDigit
	};
}

Button processButton(std::string &button) {
	if (button.size() < 3 || button[0] != '[' || button[button.size()-1] != ']') {
		std::cerr<<malformedMsg<<std::endl;
		return malformedBtn;
	}

	switch (button[1]) {
		case '*':
			return processMultiply(button);
		case '/':
			return processDivide(button);
		case 'o':
			return processOctal(button);
		case 'b':
			return processBackspace(button);
		default:
			if (button[2] == '-')
				return processReplace(button);

			return processAppend(button);
	}
}

int pressButton(Button button, int val) {
	int result = 0;
	switch (button.type) {
		case Multiply:
			result = val * button.digit;
			break;
		case Divide:
			result = val / button.digit;
			break;
		case Octal:
			{
				std::string octalVal = Parser::GetOctalStringFromNum(val);
				result = stoi(octalVal);
			}
			break;
		case Backspace:
			result = val / 10;
			break;
		case Append:
			result = val * 10 + button.digit;
			break;
		case Replace:
			std::string valStr = std::to_string(val);

			for (int i = 0; i < valStr.length(); i++) {
				if (valStr[i] == button.digit + '0')
					valStr[i] = button.altDigit + '0';
			}

			result = std::stoi(valStr);
			break;
	}

	return result < 10000 ? result : val;
}

static int processButtons(const std::vector<Button> &buttons) {
	int val = 0;

	for (auto & button : buttons)
		val = pressButton(button, val);

	return val;
}

int main() {
	std::ifstream iFile("buttons.dat");
	std::map<int,int> containerIdCounts;

	if (!iFile.is_open()) {
		std::cerr<<"File could not be opened!"<<std::endl;
		return 1;
	}

	std::string buf;
	std::vector<std::string> buttonStrings;

	std::getline(iFile, buf);

	Parser::TrimAndTokenize(buf, buttonStrings);

	std::cout<<"Found "<<buttonStrings.size()<<" buttons\n";

	std::vector<Button> buttons;
	buttons.reserve(buttonStrings.size());

	for (std::string &buttonString : buttonStrings) {
		buttons.push_back(processButton(buttonString));
	}

	std::map<int, std::string> possibleNumbers;
	possibleNumbers[0] = "(no buttons pushed)";

	int result;

	for (int i = 0; i < buttons.size(); i++) {
		result = processButtons({buttons[i]});

		if (possibleNumbers.find(result) == possibleNumbers.end())
			possibleNumbers[result] = buttonStrings[i];

		for (int j = 0; j < buttons.size(); j++) {
			result = processButtons({buttons[i], buttons[j]});

			if (possibleNumbers.find(result) == possibleNumbers.end())
				possibleNumbers[result] = buttonStrings[i] + ' ' + buttonStrings[j];

			for (int k = 0; k < buttons.size(); k++) {
				result = processButtons({buttons[i], buttons[j], buttons[k]});

				if (possibleNumbers.find(result) == possibleNumbers.end())
					possibleNumbers[result] = buttonStrings[i] + ' ' + buttonStrings[j] + ' ' + buttonStrings[k];
			}
		}
	}

	int numberSum = 0;

	std::cout<<"\nButton press combos (3 or less):\n";
	for (auto & possibleNumber : possibleNumbers) {
		numberSum += possibleNumber.first;
		std::cout<<possibleNumber.first<<": "<<possibleNumber.second<<std::endl;
	}

	std::cout<<"\nSum of all these: "<<numberSum<<std::endl;

	// Visual separation from P1 to P2

	std::queue<Work> workQueue;
	for (const auto &possibleNumber: possibleNumbers | std::views::keys) {
		for (int i = 0; i < buttons.size(); i++) {
			workQueue.push({
				possibleNumber,
				i
			});
		}
	}

	// Recursion might've been a solution to this but they're prone to
	// stack overflows when you're working with uncapped depth
	while (!workQueue.empty()) {
		Work work = workQueue.front();
		workQueue.pop();

		result = pressButton(buttons[work.buttonIdx], work.startingVal);

		if (possibleNumbers.find(result) != possibleNumbers.end())
			continue;

		possibleNumbers[result] = possibleNumbers[work.startingVal] + ' ' + buttonStrings[work.buttonIdx];

		for (int i = 0; i < buttons.size(); i++) {
			workQueue.push({
				result,
				i
			});
		}
	}

	numberSum = 0;

	std::cout<<"\nButton press combos (with results 4 digits or shorter):\n";
	for (auto & possibleNumber : possibleNumbers) {
		numberSum += possibleNumber.first;
		std::cout<<possibleNumber.first<<": "<<possibleNumber.second<<std::endl;
	}

	std::cout<<"\nSum of all these: "<<numberSum<<std::endl;

	return 0;
}
