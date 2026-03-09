#pragma once
#include <vector>
#include <iomanip>
#include "edge.h"
#include "type.h"
class Vertex{
public:

    // int originalIdx;//(0~n-1)
    // int direction;//(0~3)
    // int vertexRealIdx;//(0~4n-1)
    int score;

    std::vector<Edge> adjacentEdge;

    Vertex() : score(0) {};

    void AppendEdge(const Edge& edge){
        adjacentEdge.push_back(edge);
    }


    void SetupScore(int _score){
        score = _score;
    }

    friend std::ostream& operator<<(std::ostream& os, Vertex& vertex);

};
