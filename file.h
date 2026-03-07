#pragma once
#include <iostream>
#include <vector>
#include <fstream>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "parser.h"
#include "function.h"

void ReadFile(int& numberOfVertex,int& numberOfEdge, int& numberOfTreasure, std::vector<Vertex>& graph){
    std::string fileName;
    std::cout << "Please input the file name: ";
    std::getline(std::cin, fileName);
    std::ifstream inputFile;
    inputFile.open(fileName, std::ios::in);
    if(inputFile.fail()){
        std::cout << "Can not open file\n";
        exit(0);
    }
    
    inputFile >> numberOfVertex >> numberOfEdge >> numberOfTreasure;

    graph.resize(4*numberOfVertex);    
    InitVertexIndexAndTurnCost(graph, numberOfVertex);

    inputFile.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string inputLine;
    while(std::getline(inputFile, inputLine)){
        if(inputLine == "##Treasure") break;
        std::vector<Parameters> lineResult = ParseEdgeInput(inputLine);
        for(auto& parameter : lineResult){
            ParametersInput(graph, parameter);
        }
    }
    while(std::getline(inputFile, inputLine)){
        std::pair<int, int> indexAndScore = ParseScoreInput(inputLine);
        TreasureInput(indexAndScore, graph);
    }

    inputFile.close();
}