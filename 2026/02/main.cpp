#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::ifstream iFile("program.dat");
    std::string program;
    std::string waypoints = "roygbv";
    std::vector<std::string> waypointNames = {
        "red", "orange", "yellow", "green", "blue", "violet"
    };

    static int wayLen = waypoints.size();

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

    int position = 0;
    int prevPos;
    int index;
    for (auto & instruction : program) {
        std::cout<<"Instruction: "<<instruction<<std::endl;
        prevPos = position;
        for (int c = wayLen; c > 0; c--) {
            index = ++position % wayLen;
            if (waypoints[index] == instruction) {
                std::cout<<"Robot traveled distance "<<position - prevPos<<" to next "<<waypointNames[index]<<" waypoint\n";
                break;
            }
        }
    }

    std::cout<<"Robot traveled a total distance of "<<position<<std::endl;

    return 0;
}