#pragma once
#include <iostream>
#include <vector>
#include <fstream>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "parser.h"
#include "function.h"

std::vector<Vertex> ReadFile(){
    std::string fileName;
    std::getline(std::cin, fileName);
    std::ifstream inputFile;
    inputFile.open(fileName, std::ios::in);
    if(inputFile.fail()){
        std::cout << "Can not open file\n";
        exit(0);
    }
    
    std::vector<Vertex> graph;
    std::string inputLine;
    while(std::getline(inputFile, inputLine)){
        std::vector<Parameters> lineResult = ParseEdgeInput(inputLine);
        for(auto& parameter : lineResult){
            ParametersInput(graph, parameter);
        }
    }
    inputFile.close();
    return graph;
}