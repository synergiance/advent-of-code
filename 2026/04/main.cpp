#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <Reader.h>

using namespace Syn;

static std::string colors = "roygbv";
static int numColors = colors.size();

static char undefinedColor = '?';

int getShortestInstruction(const std::string&, int&);

int main() {
    std::ifstream iFile("barcodes.dat");
    if (!iFile.is_open()) {
        std::cout<<"Could not open file!"<<std::endl;
        return 1;
    }

    std::cout<<"File successfully opened!"<<std::endl;

    std::vector<std::string> input;
    Reader::ReadEntireFile(iFile, input);

    iFile.close();

    int instructionCount = 0;
    int roundRobin = 0;

    // I only want to instantiate this once
    // It can just get erased over and over.
    std::string barcodeInstructions;

    std::string combinedBarcode;

    for (auto & line : input) {
        instructionCount += getShortestInstruction(line, roundRobin);
        combinedBarcode.append(line);
    }

    std::cout<<std::endl;

    int combinedBarcodeInstructionCount = getShortestInstruction(combinedBarcode, roundRobin);

    std::cout<<"\nTotal instruction count for split barcodes: "<<instructionCount<<std::endl;
    std::cout<<"Instruction count for combined barcode: "<<combinedBarcodeInstructionCount<<std::endl;

    return 0;
}

int getShortestInstruction(const std::string& barcode, int& roundRobin) {

    // I only want to instantiate this once
    // It can just get erased over and over.
    std::string barcodeInstructions;

    std::cout<<"Damaged barcode: "<<barcode<<std::endl;

    for (int i = 1; i <= barcode.size(); i++) {
        barcodeInstructions.erase();

        for (int j = 0; j < i; j++)
            barcodeInstructions.push_back(undefinedColor);

        bool lengthWorks = true;

        for (int j = 0; j < barcode.size(); j++) {
            //std::cout<<"<"<<barcode[j]<<barcodeInstructions[j%i];
            if (barcode[j] == undefinedColor) {
                //std::cout<<">>";
                continue;
            }

            if (barcode[j] == barcodeInstructions[j%i]) {
                //std::cout<<"^>";
                continue;
            }

            if (barcodeInstructions[j%i] != undefinedColor) {
                //std::cout<<"x> ";
                lengthWorks = false;
                break;
            }

            barcodeInstructions[j%i] = barcode[j];
            //std::cout<<"-"<<barcode[j]<<">";
        }

        if (lengthWorks)
            break;
    }

    //std::cout<<" "<<barcodeInstructions<<std::endl;

    std::cout<<"Necessary instruction: "<<barcodeInstructions<<std::endl;

    for (char & barcodeInstruction : barcodeInstructions) {
        if (barcodeInstruction != undefinedColor) continue;

        // I decided on a round-robin rather than true random since
        // true random is unnecessary for visual diversity
        barcodeInstruction = colors[roundRobin];
        roundRobin = (roundRobin + 1) % numColors;
    }

    std::cout<<"Shortest instruction: "<<barcodeInstructions<<std::endl;

    // I really didn't want to stash this in a variable.
    std::cout<<"Reconstructed barcode: ";
    for (int i = 0; i < barcode.length(); i++)
        std::cout<<barcodeInstructions[i%barcodeInstructions.size()];
    std::cout<<std::endl;
    return barcodeInstructions.size();
}
