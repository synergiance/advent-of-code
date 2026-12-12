#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include <Parser.h>
#include <Reader.h>

using namespace Syn;

const static long long AddConst = 100000000000000;

int main() {
	std::ifstream iFile("seed_parameters.dat");

	if (!iFile.is_open()) {
		std::cerr<<"File could not be opened!"<<std::endl;
		return 1;
	}

	std::string buf;
	std::vector<std::string> tokens;

	Reader::getline(iFile, buf);
	Parser::Tokenize(buf, tokens, ' ');

	std::string seed = tokens[1];

	Reader::getline(iFile, buf);
	Parser::Tokenize(buf, tokens, ' ');

	long long passStart = std::stoi(tokens[2]);

	Reader::getline(iFile, buf);
	Parser::Tokenize(buf, tokens, ' ');

	long long passLen = std::stoi(tokens[2]);

	iFile.close();

	std::cout<<"Seed: "<<seed<<"\nPassword Start: "<<passStart<<"\nPassword Length: "<<passLen<<std::endl;

	passStart += AddConst;

	std::cout<<"Actual Password Start: "<<passStart<<std::endl;

	if (seed.empty()) {
		std::cerr<<"Seed should not be empty!\n";
		return -1;
	}

	std::string extendedSeed = seed;

	long long n = 0;
	while (extendedSeed.size() < passStart + passLen) {
		for (long long i = n * 2; i >= n; i--)
			extendedSeed.push_back(extendedSeed[i]);

		n++;
	}

	std::string password = extendedSeed.substr(passStart - 1, passLen);

	std::cout<<"Password: "<<password<<std::endl;
}