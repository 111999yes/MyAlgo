#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <limits>
#include <string>
#include <sstream>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "function.h"


Parameters ParseSingleEdge(const std::string& singleEdge, int startPointOriIdx){
    Parameters result;
    std::stringstream ss(singleEdge);
    std::string token;

    result.start = startPointOriIdx;

    std::getline(ss, token, ',');
    result.end = std::stoi(token);

    std::getline(ss, token, ',');
    result.weight = std::stod(token);

    std::getline(ss, token, ',');
    Facing direction = StringToFacing(token);
    if(direction == Facing::UNDEFINED){
        std::cout << "Invalid input format: " << token << "\n";
        exit(0);
    }
    result.direction = static_cast<int>(direction);

    return result;
}

std::vector<Parameters> ParseEdgeInput(const std::string& input){
    std::vector<Parameters> result;
    std::size_t idx = input.find(":");
    if(idx == std::string::npos){
        std::cout << "Invalid input format: " << input << "\n";
        exit(0);
    }
    int startPointOriIdx = std::stoi(input.substr(0, idx));
    std::size_t start = idx + 1;
    while(true){
        std::size_t startIdx = input.find("(", start);
        if(startIdx == std::string::npos)
            break;
        std::size_t endIdx = input.find(")", startIdx);
        if(endIdx == std::string::npos)
            break;
        result.push_back(ParseSingleEdge(input.substr(startIdx + 1, endIdx - startIdx - 1), startPointOriIdx));
        start = endIdx + 1;
    }
    return result;
}

std::vector<Parameters> ParseCsvLine(const std::string& input){
    std::vector<Parameters> result;

    std::stringstream ss(input);
    std::string cell;

    std::vector<std::string> cols;

    while(std::getline(ss, cell, ',')){
        cols.push_back(cell);
    }
    
    int start = std::stoi(cols[0]) - 1;

    for(std::size_t i = 1; i < cols.size(); ++i){
        if(cols[i] != ""){
            int end = std::stoi(cols[i]) - 1;
            
            Parameters pa;
            pa.start = start;
            pa.end = end;
            pa.weight = Constant::Straight_Cost;

            switch(i - 1){
                case 0: pa.direction = 0; break;
                case 1: pa.direction = 1; break;
                case 2: pa.direction = 2; break;
                case 3: pa.direction = 3; break;
            }
            cout << pa.start << " " << pa.end << " " << pa.direction << std::endl;
            result.push_back(pa);
        }
    }
    return result;
}

std::pair<int, int> ParseScoreInput(const std::string& input){
    std::pair<int, int> result;
    std::size_t idx = input.find(':');
    if(idx == std::string::npos){
        std::cout << "Invalid input format: " << input << "\n";
        exit(0);
    }
    result.first = std::stoi(input.substr(0, idx));
    result.second = std::stoi(input.substr(idx + 1));
    return result;
}

bool isFinish(std::string input){
    input = Upper(input);
    input = RemoveSpace(input);
    if(input == "Q") return true;
    return false;
}
