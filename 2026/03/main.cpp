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
    Grid<bool> gridTrees(width, height);
    Grid<bool> alignedTrees(width, height);
    Grid<bool> smallGrid(width, height);

    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            treeMap[{j, i}] = input[i][j] == '#';

    gridTrees.Fill(false);
    alignedTrees.Fill(false);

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
                    gridTrees[{x,y}] = gridTrees[{x+s,y}] = gridTrees[{x,y+s}] = gridTrees[{x+s,y+s}] = true;
                    alignedTrees[{x,y}] = alignedTrees[{x+s,y}] = alignedTrees[{x,y+s}] = alignedTrees[{x+s,y+s}] = true;
                    if (s < 8) smallGrid[{x,y}] = smallGrid[{x+s,y}] = smallGrid[{x,y+s}] = smallGrid[{x+s,y+s}] = true;
                    alignedSquareCount++;
                    squareCount++;
                }

                for (int r = 1; r < s; r++) {
                    if (treeMap[{x+r,y}] && treeMap[{x+s,y+r}] && treeMap[{x,y+s-r}] && treeMap[{x+s-r,y+s}]) {
                        gridTrees[{x+r,y}] = gridTrees[{x+s,y+r}] = gridTrees[{x,y+s-r}] = gridTrees[{x+s-r,y+s}] = true;
                        if (s < 8) smallGrid[{x+r,y}] = smallGrid[{x+s,y+r}] = smallGrid[{x,y+s-r}] = smallGrid[{x+s-r,y+s}] = true;
                        std::cout<<"Found rotated square at ("<<x<<","<<y<<") with size "<<s+1<<" and rotation "<<r<<std::endl;
                        squareCount++;
                    }
                }
            }
        }
    }

    std::cout<<std::endl;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (smallGrid[{x,y}])
                std::cout<<"\x1b[35m"<<input[y][x]<<"\x1b[0m";
            else if (alignedTrees[{x,y}])
                std::cout<<"\x1b[36m"<<input[y][x]<<"\x1b[0m";
            else if (gridTrees[{x,y}])
                std::cout<<"\x1b[34m"<<input[y][x]<<"\x1b[0m";
            else if (treeMap[{x,y}])
                std::cout<<"\x1b[32m"<<input[y][x]<<"\x1b[0m";
            else
                std::cout<<"\x1b[33m"<<input[y][x]<<"\x1b[0m";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;

    std::cout<<"Square count: "<<squareCount<<std::endl;
    std::cout<<"Aligned: "<<alignedSquareCount<<std::endl;

    iFile.close();
    return 0;
}