#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <Reader.h>
#include <Grid.h>
#include <Coordinate.h>

using namespace Syn;

int main() {
    std::ifstream iFile("treemap.dat");
    if (!iFile.is_open()) {
        std::cout<<"Could not open file!"<<std::endl;
        return 1;
    }

    std::cout<<"File successfully opened!"<<std::endl;

    std::vector<std::string> input;
    Reader::ReadEntireFile(iFile, input);

    int width = (int)input[0].size();
    int height = (int)input.size();

    std::cout<<"Map size: "<<width<<"x"<<height<<std::endl;

    Grid<bool> treeMap(width, height);

    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            treeMap[{j, i}] = input[i][j] == '#';

    int sizeMax = width > height ? width : height;

    width--;
    height--;

    int squareCount = 0;
    int alignedSquareCount = 0;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            for (int s = 1; s < sizeMax; s++) {
                if (s + y > height || s + x > width)
                    break;

                if (treeMap[{x,y}] && treeMap[{x+s,y}] && treeMap[{x,y+s}] && treeMap[{x+s,y+s}]) {
                    std::cout<<"Found aligned square at ("<<x<<","<<y<<") with size "<<s+1<<std::endl;
                    alignedSquareCount++;
                    squareCount++;
                }

                for (int r = 1; r < s; r++) {
                    if (treeMap[{x+r,y}] && treeMap[{x+s,y+r}] && treeMap[{x,y+s-r}] && treeMap[{x+s-r,y+s}]) {
                        std::cout<<"Found rotated square at ("<<x<<","<<y<<") with size "<<s+1<<" and rotation "<<r<<std::endl;
                        squareCount++;
                    }
                }
            }
        }
    }

    std::cout<<"Square count: "<<squareCount<<std::endl;
    std::cout<<"Aligned: "<<alignedSquareCount<<std::endl;

    iFile.close();
    return 0;
}