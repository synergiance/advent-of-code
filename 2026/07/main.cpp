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
		between,
		twiceAsFar
	};

	struct Instruction {
		InstructionType type = unknown;
		Coordinate coord{};
		std::string pointA;
		std::string pointB;
	};
}

class LocationProcessor {
public:
	std::map<std::string, std::vector<Instruction>> locations;

	void AddInstruction(const std::string &location, const Instruction& inst) {
		if (inst.type == at || locations.find(location) == locations.end()) {
			locations[location] = {inst};
			return;
		}

		locations[location].push_back(inst);
	}

	void CalculateImplied() {
		std::map<std::string, std::vector<Instruction>> additionalLocations;

		for (const auto & location: locations) {
			for (const auto & inst : location.second) {
				if (inst.type == at)
					continue;

				if (inst.type == from) {
					Instruction newInst = {
						from,
						inst.coord * -1,
						location.first
					};

					if (additionalLocations.find(inst.pointA) == additionalLocations.end())
						additionalLocations[inst.pointA] = {newInst};
					else
						additionalLocations[inst.pointA].push_back(newInst);

					continue;
				}

				if (inst.type == between) {
					Instruction newInstA = {
						.type = twiceAsFar,
						.pointA = inst.pointB,
						.pointB = location.first
					};

					Instruction newInstB = {
						.type = twiceAsFar,
						.pointA = inst.pointA,
						.pointB = location.first
					};

					if (additionalLocations.find(inst.pointA) == additionalLocations.end())
						additionalLocations[inst.pointA] = {newInstA};
					else
						additionalLocations[inst.pointA].push_back(newInstA);

					if (additionalLocations.find(inst.pointB) == additionalLocations.end())
						additionalLocations[inst.pointB] = {newInstB};
					else
						additionalLocations[inst.pointB].push_back(newInstB);
				}
			}
		}

		std::cout<<"Found "<<additionalLocations.size()<<" locations to merge in\n\n";

		for (const auto & additionalLocation : additionalLocations) {
			if (locations.find(additionalLocation.first) == additionalLocations.end()) {
				locations[additionalLocation.first] = {};
			}

			for (const auto & inst : additionalLocation.second)
				locations[additionalLocation.first].push_back(inst);
		}
	}

	void FindLocation(const std::string& location) {
		std::queue<std::string> processTreeQueue;
		std::stack<std::string> processTreeStack;
		std::set<std::string> trackedLocations;
		std::set<std::string> unknownLocations;

		processTreeQueue.push(location);
		trackedLocations.insert(location);

		while (!processTreeQueue.empty()) {
			std::string currentLocation = processTreeQueue.front();
			processTreeQueue.pop();

			for (const Instruction& inst : locations[currentLocation]) {
				std::cout<<currentLocation<<"'s location ";

				if (inst.type == unknown) {
					std::cout<<"is unknown! We should investigate.\n";
					unknownLocations.insert(currentLocation);
					continue;
				}

				if (inst.type == at) {
					std::cout<<"is already known: ("<<inst.coord.x<<","<<inst.coord.y<<")\n";
					break;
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
				} else if (inst.type == twiceAsFar) {
					std::cout<<"lays twice as far from location "<<inst.pointA<<" as "<<inst.pointB<<std::endl;

					if (trackedLocations.count(inst.pointA) == 0) {
						processTreeQueue.push(inst.pointA);
						trackedLocations.insert(inst.pointA);
					}

					if (trackedLocations.count(inst.pointB) == 0) {
						processTreeQueue.push(inst.pointB);
						trackedLocations.insert(inst.pointB);
					}
				}
			}

			processTreeStack.push(currentLocation);
		}

		std::cout<<std::endl;

		while (!processTreeStack.empty()) {
			std::string currentLocation = processTreeStack.top();
			processTreeStack.pop();

			for (const Instruction& inst : locations[currentLocation]) {
				if (inst.type == at) {
					std::cout<<currentLocation<<"'s location is already calculated at "<<inst.coord.x<<","<<inst.coord.y<<std::endl;
					break;
				}

				if (locations.find(inst.pointA) == locations.end() || locations[inst.pointA][0].type != at) {
					std::cout<<currentLocation<<"'s dependency "<<inst.pointA<<" does not have a location.\n";
					continue;
				}

				if (inst.type == from) {
					Coordinate otherCoord = locations[inst.pointA][0].coord;
					Coordinate newCoord = otherCoord + inst.coord;

					std::cout<<currentLocation<<"'s location of "<<newCoord.x<<","<<newCoord.y<<" is now known";
					std::cout<<" ("<<otherCoord.x<<","<<otherCoord.y<<" + "<<inst.coord.x<<","<<inst.coord.y<<")\n";

					locations[currentLocation][0].coord = newCoord;
					locations[currentLocation][0].type = at;

					break;
				}

				if (inst.type == between) {
					if (locations.find(inst.pointB) == locations.end() || locations[inst.pointB][0].type != at)
						continue;

					Coordinate positionA = locations[inst.pointA][0].coord;
					Coordinate positionB = locations[inst.pointB][0].coord;
					Coordinate newCoord = (positionA + positionB) / 2;

					std::cout<<currentLocation<<"'s location of "<<newCoord.x<<","<<newCoord.y<<" is now known";
					std::cout<<" (("<<positionA.x<<","<<positionA.y<<" + "<<positionB.x<<","<<positionB.y<<") / 2)\n";

					locations[currentLocation][0].coord = newCoord;
					locations[currentLocation][0].type = at;

					break;
				}

				if (inst.type == twiceAsFar) {
					if (locations.find(inst.pointB) == locations.end() || locations[inst.pointB][0].type != at)
						continue;

					Coordinate positionA = locations[inst.pointA][0].coord;
					Coordinate positionB = locations[inst.pointB][0].coord;
					Coordinate newCoord = positionB + positionB - positionA; // Simple extrapolation

					std::cout<<currentLocation<<"'s location of "<<newCoord.x<<","<<newCoord.y<<" is now known";
					std::cout<<" ("<<positionB.x<<","<<positionB.y<<" * 2 - "<<positionA.x<<","<<positionA.y<<")\n";

					locations[currentLocation][0].coord = newCoord;
					locations[currentLocation][0].type = at;

					break;
				}
			}

			if (locations[currentLocation][0].type != at) {
				std::cout<<currentLocation<<"'s location could not be determined!\n";
			}
		}
	}
};

int main () {
	std::ifstream iFile("location_instructions.dat");

	if (!iFile.is_open()) {
		std::cerr<<"File could not be opened!"<<std::endl;
		return 1;
	}

	LocationProcessor locationProcessor;

	//std::map<std::string, std::vector<Instruction>> locations;
	std::vector<std::string> tokens;
	std::string buf;
	std::string coordX;
	std::string coordY;

	while (std::getline(iFile, buf)) {
		size_t bufferLen = buf.size();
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

			locationProcessor.AddInstruction(tokens[0], inst);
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

			locationProcessor.AddInstruction(tokens[0], inst);
		}

		if (tokens[2] == "between") {
			inst.type = between;
			inst.pointA = tokens[3];
			inst.pointB = tokens[5];

			locationProcessor.AddInstruction(tokens[0], inst);
		}
	}

	iFile.close();

	std::cout<<"Read "<<locationProcessor.locations.size()<<" locations\n\n";

	size_t numLocations = locationProcessor.locations.size();

	locationProcessor.CalculateImplied();

	numLocations = locationProcessor.locations.size() - numLocations;

	std::cout<<"Found "<<numLocations<<" implied locations, bring the total to "<<locationProcessor.locations.size()<<std::endl<<std::endl;

	static std::string shovelStr = "SHOVEL";
	static std::string xStr = "X";

	locationProcessor.FindLocation(shovelStr);
	std::cout<<std::endl;
	locationProcessor.FindLocation(xStr);

	return 0;
}