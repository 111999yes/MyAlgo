#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <limits>
#include <string>
#include <sstream>

#include "type.h"
#include "edge.h"
#include "turnVertex.h"
#include "function.h"

struct EdgeParserResult{
    int startPoint;
    std::vector<Edge> adjacentEdges;
};

void ParseSingleEdge(EdgeParserResult& result, const std::string& singleEdge){
    std::stringstream ss(singleEdge);
    std::string token;

    Edge edge;
    std::getline(ss, token, ',');
    int endPointOriIdx = std::stoi(token);
    std::getline(ss, token, ',');
    edge.weight = std::stod(token);
    std::getline(ss, token, ',');
    Facing direction = StringToFacing(token);
    if(direction == Facing::UNDEFINED){
        std::cout << "Invalid input format: " << token << "\n";
        exit(0);
    }
    int endRealIdx = GetVertexRealIdx(endPointOriIdx, direction);
    edge.terminal = endRealIdx;
    result.adjacentEdges.push_back(edge);
}

EdgeParserResult ParseEdgeInput(const std::string& input){
    EdgeParserResult result;
    std::size_t idx = input.find(":");
    if(idx == std::string::npos){
        std::cout << "Invalid input format: " << input << "\n";
        exit(0);
    }
    result.startPoint = std::stoi(input.substr(0, idx));
    std::size_t start = idx + 1;
    while(true){
        std::size_t startIdx = input.find("(", start);
        if(startIdx == std::string::npos)
            break;
        std::size_t endIdx = input.find(")", startIdx);
        if(endIdx == std::string::npos)
            break;
        ParseSingleEdge(result, input.substr(startIdx + 1, endIdx - startIdx - 1));
        start = endIdx + 1;
    }
    return result;
}