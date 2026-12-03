#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

static int runProgram(const std::string& program);

static std::string waypoints = "roygbv";
static int wayLen = waypoints.size();

/*
static std::vector<std::string> waypointNames = {
    "red", "orange", "yellow", "green", "blue", "violet"
};
*/

int main() {
    std::ifstream iFile("program.dat");
    std::string program;

    if (!iFile.is_open()) {
        std::cerr<<"File could not be opened!"<<std::endl;
        return 1;
    }

    if (!std::getline(iFile, program)) {
        std::cerr<<"File could not be read!"<<std::endl;
        return 1;
    }

    int bufferLen = program.size();
    if (bufferLen > 0 && program[bufferLen-1] == '\r')
        program.erase(bufferLen-1);

    if (program.empty()) {
        std::cerr<<"File could not be read!"<<std::endl;
        return 1;
    }

    std::cout<<"Program: "<<program<<std::endl;

    int distance = runProgram(program);

    std::cout<<"Robot would travel a total distance of "<<distance<<" under the original program\n";

    std::unordered_map<char, int> totals;

    for (auto & waypoint : waypoints)
        totals[waypoint] = 0;

    for (auto & instruction : program)
        totals[instruction]++;

    std::string newProgram;

    for (int i = wayLen; i > 0; i--) {
        char waypoint = waypoints[i%wayLen];
        int instCount = totals[waypoint];

        for (int j = 0; j < instCount; j++)
            newProgram.push_back(waypoint);
    }

    std::cout<<"Revised program: "<<newProgram<<std::endl;

    distance = runProgram(newProgram);

    std::cout<<"Robot will travel a total distance of "<<distance<<" under the revised program\n";

    return 0;
}

int runProgram(const std::string& program) {
    int position = 0;
    //int prevPos;
    int index;
    for (auto & instruction : program) {
        //std::cout<<"Instruction: "<<instruction<<std::endl;
        //prevPos = position;
        for (int c = wayLen; c > 0; c--) {
            index = ++position % wayLen;
            if (waypoints[index] == instruction) {
                //std::cout<<"Robot traveled distance "<<position - prevPos<<" to next "<<waypointNames[index]<<" waypoint\n";
                break;
            }
        }
    }

    return position;
}