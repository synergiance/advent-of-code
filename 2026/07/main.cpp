#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <map>
#include <set>

#include <Parser.h>
#include <Coordinate.h>

using namespace Syn;

namespace {
	enum InstructionType {
		unknown,
		at,
		from,
		between
	};

	struct Instruction {
		InstructionType type = unknown;
		Coordinate coord{};
		std::string pointA;
		std::string pointB;
	};
}

int main () {
	std::ifstream iFile("location_instructions.dat");

	if (!iFile.is_open()) {
		std::cerr<<"File could not be opened!"<<std::endl;
		return 1;
	}

	std::map<std::string, Instruction> instructions;
	std::vector<std::string> tokens;
	std::string buf;
	std::string coordX;
	std::string coordY;

	while (std::getline(iFile, buf)) {
		int bufferLen = buf.size();
		if (bufferLen > 0 && buf[bufferLen-1] == '\r')
			buf.erase(bufferLen-1);

		if (buf.empty()) continue;

		Parser::Tokenize(buf, tokens);

		Instruction inst = {};

		if (tokens[2] == "at") {
			inst.type = at;
			Parser::Split(tokens[3], coordX, coordY, ',');
			inst.coord = {
				stoi(coordX),
				stoi(coordY)
			};
			instructions[tokens[0]] = inst;
		}

		if (tokens[3] == "from") {
			inst.type = from;
			Parser::Split(tokens[2], coordX, coordY, ',');
			Parser::Trim(coordX, '+');
			Parser::Trim(coordY, '+');
			inst.coord = {
				stoi(coordX),
				stoi(coordY)
			};
			inst.pointA = tokens[4];
			instructions[tokens[0]] = inst;
		}

		if (tokens[2] == "between") {
			inst.type = between;
			inst.pointA = tokens[3];
			inst.pointB = tokens[5];
			instructions[tokens[0]] = inst;
		}
	}

	iFile.close();

	std::cout<<"Read "<<instructions.size()<<" instructions\n\n";

	static std::string shovelStr = "SHOVEL";
	static std::string xStr = "X";

	std::queue<std::string> processTreeQueue;
	std::stack<std::string> processTreeStack;
	std::set<std::string> trackedLocations;
	std::set<std::string> unknownLocations;

	processTreeQueue.push(shovelStr);
	trackedLocations.insert(shovelStr);
	processTreeQueue.push(xStr);
	trackedLocations.insert(xStr);

	while (!processTreeQueue.empty()) {
		std::string currentLocation = processTreeQueue.front();
		processTreeQueue.pop();

		Instruction inst = instructions[currentLocation];

		std::cout<<currentLocation<<"'s location ";

		if (inst.type == unknown) {
			std::cout<<"is unknown! We should investigate.\n";
			unknownLocations.insert(currentLocation);
			continue;
		}

		if (inst.type == at) {
			std::cout<<"is already known: ("<<inst.coord.x<<","<<inst.coord.y<<")\n";
			continue;
		}

		if (inst.type == from) {
			std::cout<<"is at an offset of ("<<inst.coord.x<<","<<inst.coord.y<<") from "<<inst.pointA<<std::endl;

			if (trackedLocations.count(inst.pointA) == 0) {
				processTreeQueue.push(inst.pointA);
				trackedLocations.insert(inst.pointA);
			}
		} else if (inst.type == between) {
			std::cout<<"lays halfway between locations "<<inst.pointA<<" and "<<inst.pointB<<std::endl;

			if (trackedLocations.count(inst.pointA) == 0) {
				processTreeQueue.push(inst.pointA);
				trackedLocations.insert(inst.pointA);
			}

			if (trackedLocations.count(inst.pointB) == 0) {
				processTreeQueue.push(inst.pointB);
				trackedLocations.insert(inst.pointB);
			}
		}

		processTreeStack.push(currentLocation);
	}

	std::cout<<std::endl;

	while (!processTreeStack.empty()) {
		std::string currentLocation = processTreeStack.top();
		processTreeStack.pop();

		Instruction inst = instructions[currentLocation];

		if (inst.type == at) {
			std::cout<<"What's this doing here? ("<<currentLocation<<") This should be impossible.\n";
			continue;
		}

		if (inst.type == from) {
			Coordinate otherCoord = instructions[inst.pointA].coord;
			Coordinate newCoord = otherCoord + inst.coord;
			std::cout<<currentLocation<<"'s location of "<<newCoord.x<<","<<newCoord.y<<" is now known";
			std::cout<<" ("<<otherCoord.x<<","<<otherCoord.y<<" + "<<inst.coord.x<<","<<inst.coord.y<<")\n";
			instructions[currentLocation].coord = newCoord;
		    instructions[currentLocation].type = at;
		} else if (inst.type == between) {
			Coordinate positionA = instructions[inst.pointA].coord;
			Coordinate positionB = instructions[inst.pointB].coord;
			Coordinate newCoord = (positionA + positionB) / 2;
			std::cout<<currentLocation<<"'s location of "<<newCoord.x<<","<<newCoord.y<<" is now known";
			std::cout<<" (("<<positionA.x<<","<<positionA.y<<" + "<<positionB.x<<","<<positionB.y<<") / 2)\n";
			instructions[currentLocation].coord = newCoord;
			instructions[currentLocation].type = at;
		}
	}

	return 0;
}