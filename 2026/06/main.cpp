#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>

#include <Reader.h>
#include <Parser.h>

#include "Grid.h"

using namespace Syn;

Coordinate transform(Coordinate coord, Coordinate offsets, Coordinate xMask, Coordinate yMask) {
	const Coordinate newCoord = xMask * coord.x + yMask * coord.y + offsets;
	return newCoord;
}

int main() {
	std::ifstream iFile("lights.dat");
	if (!iFile.is_open()) {
		std::cout<<"Could not open file!"<<std::endl;
		return 1;
	}

	std::cout<<"File successfully opened!"<<std::endl;

	std::vector<std::string> input;
	Reader::ReadEntireFile(iFile, input);

	iFile.close();

	std::map<int, std::set<int>> lights;

	std::string left;
	std::string right;
	std::vector<std::string> tokens;

	std::cout<<"\nInstructions: \n";
	for (auto & line: input) {
		Parser::Split(line, left, right, '-');
		Parser::Tokenize(right, tokens, ',');

		std::cout<<line<<std::endl;

		int id = stoi(left);
		std::set<int> connections;

		if (lights.find(id) != lights.end())
			connections = lights[id];

		for (std::string & token : tokens)
			connections.insert(stoi(token));

		lights[id] = connections;

		for (int connection : connections) {
			std::set<int> additionalConnections;

			if (lights.find(connection) == lights.end()) {
				additionalConnections.clear();
			} else {
				additionalConnections = lights[connection];
			}

			additionalConnections.insert(id);
			lights[connection] = additionalConnections;
		}

		tokens.clear();
	}

	std::cout<<"\nLights: \n";
	for (auto & light : lights) {
		std::cout<<"["<<light.first<<"] ->";
		for (int connection : light.second)
			std::cout<<" "<<connection;
		std::cout<<std::endl;
	}

	// Let's find our first corner.

	UnboundedGrid<int> lightArray;
	std::map<int,Coordinate> sortedLights;

	for (auto & light : lights) {
		if (light.second.size() == 2) {
			lightArray[{0, 0}] = light.first;
			sortedLights.insert({light.first, {0, 0}});
			break;
		}
	}

	std::cout<<"\nFirst corner: "<<lightArray[{0,0}]<<std::endl;

	// And now the first edge

	int width = 1;
	int currentId = lightArray[{0,0}];
	int prevId = -1;
	int nextId;
	while (width < lights.size()) {

		//std::cout<<"Checking candidates for "<<currentId<<"...";

		for (int id : lights[currentId]) {
			//std::cout<<" "<<id;

			if (id != prevId && lights[id].size() < 4) {
				nextId = id;
				break;
			}
		}

		//std::cout<<" found\n";

		Coordinate coord  = {
			width++,
			0
		};

		lightArray[coord] = nextId;
		prevId = currentId;
		currentId = nextId;

		sortedLights.insert({currentId, coord});

		if (lights[currentId].size() == 2)
			break;
	}

	std::cout<<"Second corner: "<<currentId<<std::endl;
	//std::cout<<"Width: "<<width<<std::endl;

	int height = 1;
	bool finalLine = false;
	while (height < lights.size()) {
		int prevId = lightArray[{0, height - 1}];

		for (int id : lights[prevId]) {
			if (sortedLights.count(id) == 0) {
				currentId = id;
				break;
			}
		}

		lightArray[{0, height}] = currentId;
		sortedLights.insert({currentId, {0, height}});

		if (lights[currentId].size() == 2) {
			std::cout<<"Third corner: "<<currentId<<std::endl;
			finalLine = true;
		}

		int x = 1;
		while (x < width) {
			for (int id : lights[currentId]) {
				if (sortedLights.count(id) == 0 && lights[id].count(lightArray[{x, height - 1}]) > 0) {
					nextId = id;
					break;
				}
			}

			Coordinate coord = {
				x++,
				height
			};

			lightArray[coord] = nextId;
			sortedLights.insert({nextId, coord});
			prevId = currentId;
			currentId = nextId;

			if (!finalLine && lights[currentId].size() < 4) {
				break;
			}

			if (finalLine && lights[currentId].size() == 2) {
				std::cout<<"Fourth corner: "<<currentId<<std::endl;
				break;
			}
		}

		height++;

		if (finalLine)
			break;
	}

	std::cout<<"Dimensions: "<<width<<"x"<<height<<std::endl;

	std::cout<<std::endl;
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			std::cout<<std::setfill(' ')<<std::setw(5)<<lightArray[{x,y}];
		}

		std::cout<<std::endl<<std::endl;
	}

	Coordinate middleCoord {
		(width - 1) / 2,
		(height - 1) / 2
	};

	std::cout<<"Middle light: "<<lightArray[middleCoord]<<std::endl;

	std::cout<<"\nCurrent positions:\n";
	std::cout<<"1: "<<sortedLights[1].x<<","<<sortedLights[1].y<<std::endl;
	std::cout<<"2: "<<sortedLights[2].x<<","<<sortedLights[2].y<<std::endl;
	std::cout<<"3: "<<sortedLights[3].x<<","<<sortedLights[3].y<<std::endl;
	std::cout<<"2026: "<<sortedLights[2026].x<<","<<sortedLights[2026].y<<std::endl;

	Coordinate nominalCoordinates[3] = {
		{47, 30},
		{29, 59},
		{56, 35}
	};

	Coordinate offsets {
		0,
		0
	};

	Coordinate xMask {
		1,
		0
	};

	Coordinate yMask {
		0,
		1
	};

	bool foundTransform = false;

	for (int i = 0; i < 2; i++) {
		xMask = {
			i == 0 ? 1 : -1,
			0
		};

		for (int j = 0; j < 2; j++) {
			yMask = {
				0,
				i == 0 ? 1 : -1
			};

			for (int k = 0; k < 2; k++) {
				if (k > 0) {
					xMask.y = xMask.x;
					xMask.x = 0;
					yMask.x = yMask.y;
					yMask.y = 0;
				}

				offsets = nominalCoordinates[0] - transform(sortedLights[1], {0, 0}, xMask, yMask);

				if (transform(sortedLights[2], offsets, xMask, yMask) != nominalCoordinates[1])
					continue;

				if (transform(sortedLights[3], offsets, xMask, yMask) != nominalCoordinates[2])
					continue;

				foundTransform = true;
				break;
			}

			if (foundTransform)
				break;
		}

		if (foundTransform)
			break;
	}

	if (!foundTransform) {
		std::cerr<<"Could not compute transform!";
		return -1;
	}

	std::cout<<"\nOffset: "<<offsets.x<<","<<offsets.y<<std::endl;
	std::cout<<"X Mask: "<<xMask.x<<","<<xMask.y<<std::endl;
	std::cout<<"Y Mask: "<<yMask.x<<","<<yMask.y<<std::endl;

	Coordinate loc = transform(sortedLights[2026], offsets, xMask, yMask);
	std::cout<<"\n2026 Location: "<<loc.x<<","<<loc.y;

	return  0;
}
