#pragma once
#include <vector>

#include "edge.h"
#include "type.h"

class Vertex{
public:

    int score;

    std::vector<Edge> adjacentEdge;

    Vertex() : score(0) {};

    void AppendEdge(const Edge& edge){
        adjacentEdge.push_back(edge);
    }

    void SetupScore(int _score){
        score = _score;
    }
    
};