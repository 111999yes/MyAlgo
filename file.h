#pragma once
#include <iostream>
#include <vector>
#include <fstream>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "parser.h"
#include "function.h"

void ReadFile(int& numberOfVertex,int& numberOfEdge, std::vector<Vertex>& graph){
    std::string fileName;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, fileName);
    std::ifstream inputFile;
    inputFile.open(fileName, std::ios::in);
    if(inputFile.fail()){
        std::cout << "Can not open file\n";
        exit(0);
    }
    
    std::string initNumbers;
    std::getline(inputFile, initNumbers);
    std::stringstream ss(initNumbers);
    int init_num;
    ss >> init_num;
    numberOfVertex = init_num;
    ss >> init_num;
    numberOfEdge = init_num;
    graph.resize(4*numberOfVertex);    
    InitVertexIndexAndTurnCost(graph, numberOfVertex);

    std::string inputLine;
    while(std::getline(inputFile, inputLine)){
        std::vector<Parameters> lineResult = ParseEdgeInput(inputLine);
        for(auto& parameter : lineResult){
            ParametersInput(graph, parameter);
        }
    }

    inputFile.close();
}