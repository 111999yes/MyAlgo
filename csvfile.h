#pragma once
#include <fstream>
#include <sstream>
#include <vector>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "parser.h"
#include "function.h"

int CountFileLines(const std::string& fileName){

    std::ifstream file(fileName);

    int lines = 0;
    std::string line;

    while(std::getline(file, line)){
        ++lines;
    }
    
    return lines;
}

void ReadCsvFile(int& numberOfVertex, std::vector<Vertex>& graph, const std::string& _fileName){
    std::string fileName = _fileName;
    // std::cout << "Please input the file name: \n";
    // std::getline(std::cin, fileName);
    std::ifstream inputFile;
    inputFile.open(fileName, std::ios::in);
    if(inputFile.fail()){
        std::cout << "Can not open file\n";
        exit(0);
    }

    numberOfVertex = CountFileLines(fileName) - 1;

    graph.assign(4 * numberOfVertex, Vertex());
    InitVertexIndexAndTurnCost(graph, numberOfVertex);

    std::string inputLine;
    std::getline(inputFile, inputLine);
    while(std::getline(inputFile, inputLine)){
        std::vector<Parameters> lineResult = ParseCsvLine(inputLine);
        for(const auto& parameter : lineResult){
            ParametersInput(graph, parameter);
        }
    }

    inputFile.close();

}