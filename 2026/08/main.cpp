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

	std::vector<long long> passMap;

	long long trackedSize = seed.length();

	long long n = 0;
	while (trackedSize < passStart + passLen) {
		passMap.push_back(trackedSize);

		trackedSize += n + 1;

		n++;
	}

	std::cout<<"Iterations of seed lengthening: "<<n-1<<std::endl;
	std::cout<<"Lengthened seed: "<<trackedSize<<std::endl;

	std::string password;

	for (long long i = 0; i < passLen; i++) {
		long long pos = i + passStart - 1;

		for (long long j = passMap.size() - 1; j >= 0; j--) {
			if (pos < passMap[j])
				continue;

			pos -= passMap[j];
			pos = j * 2 - pos;
		}

		password.push_back(seed[pos]);
	}

	std::cout<<"Password: "<<password<<std::endl;
}