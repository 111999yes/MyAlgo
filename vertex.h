#pragma once
#include <vector>
#include <iomanip>
#include "edge.h"
#include "type.h"
class Vertex{
public:

    int originalIdx;//(0~n-1)
    int direction;//(0~3)
    int vertexRealIdx;//(0~4n-1)

    std::vector<Edge> adjacentEdge;

    Vertex() {};
    Vertex(int _originalIdx, int _dir) : originalIdx(_originalIdx), direction(_dir) {
        vertexRealIdx = 4 * originalIdx + direction;
        adjacentEdge = {};
    }

    void AppendEdge(const Edge& edge){
        adjacentEdge.push_back(edge);
    }

    friend std::ostream& operator<<(std::ostream& os, Vertex& vertex);
};