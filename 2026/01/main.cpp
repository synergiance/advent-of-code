#include <iostream>
#include <fstream>
#include <string>
#include <map>

int main() {
    std::ifstream iFile("container_ids.dat");
    std::string buf;
    std::map<int,int> containerIdCounts;

    if (!iFile.is_open()) {
        std::cerr<<"File could not be opened!"<<std::endl;
        return 1;
    }

    while (std::getline(iFile, buf)) {
        int bufferLen = buf.size();
        if (bufferLen > 0 && buf[bufferLen-1] == '\r')
            buf.erase(bufferLen-1);

        if (buf.empty()) continue;

        std::cout<<"Buffer: "<<buf<<std::endl;

        int id = atoi(buf.c_str());
        if (containerIdCounts.find(id) == containerIdCounts.end()) {
            containerIdCounts[id] = 1;
        } else {
            containerIdCounts[id]++;
        }
    }

    std::cout<<"\nContainer counts:\n";

    int topIds[3];
    int topCounts[3];

    int bottomCounts[3];
    int bottomIds[3];

    for (int i = 0; i < 3; i++)
        topIds[i] = topCounts[i] = 0;

    for (int i = 0; i < 3; i++)
        bottomIds[i] = bottomCounts[i] = 65536;

    for (auto & containerIdCount : containerIdCounts) {
        int id = containerIdCount.first;
        int count = containerIdCount.second;

        std::cout<<"There were "<<count<<" of container #"<<id<<std::endl;

        if (count < topCounts[2]) continue;

        if (count < topCounts[1]) {
            topCounts[2] = count;
            topIds[2] = id;

            continue;
        }

        topCounts[2] = topCounts[1];
        topIds[2] = topIds[1];

        if (count < topCounts[0]) {
            topCounts[1] = count;
            topIds[1] = id;

            continue;
        }

        topCounts[1] = topCounts[0];
        topIds[1] = topIds[0];

        topCounts[0] = count;
        topIds[0] = id;
    }

    for (auto & containerIdCount : containerIdCounts) {
        int id = containerIdCount.first;
        int count = containerIdCount.second;

        if (count > bottomCounts[2]) continue;

        if (count > bottomCounts[1]) {
            bottomCounts[2] = count;
            bottomIds[2] = id;

            continue;
        }

        bottomCounts[2] = bottomCounts[1];
        bottomIds[2] = bottomIds[1];

        if (count > bottomCounts[0]) {
            bottomCounts[1] = count;
            bottomIds[1] = id;

            continue;
        }

        bottomCounts[1] = bottomCounts[0];
        bottomIds[1] = bottomIds[0];

        bottomCounts[0] = count;
        bottomIds[0] = id;
    }

    std::cout<<"\nMost common ID: #"<<topIds[0]<<" ("<<topCounts[0]<<"x)\n";
    std::cout<<"Second most common ID: #"<<topIds[1]<<" ("<<topCounts[1]<<"x)\n";
    std::cout<<"Third most common ID: #"<<topIds[2]<<" ("<<topCounts[2]<<"x)\n";

    int topProduct = topIds[0] * topIds[1] * topIds[2];

    std::cout<<"\nIf we multiply those together, we get "<<topProduct<<std::endl;

    std::cout<<"\nLeast common ID: #"<<bottomIds[0]<<" ("<<bottomCounts[0]<<"x)\n";
    std::cout<<"Second least common ID: #"<<bottomIds[1]<<" ("<<bottomCounts[1]<<"x)\n";
    std::cout<<"Third least common ID: #"<<bottomIds[2]<<" ("<<bottomCounts[2]<<"x)\n";

    int bottomProduct = bottomIds[0] * bottomIds[1] * bottomIds[2];

    std::cout<<"\nIf we multiply those together, we get "<<bottomProduct<<std::endl;
}
