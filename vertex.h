#pragma once
#include <set>

#include "edge.h"

class Vertex{
public:

    int vertexIdx;
    std::set<Edge> adjacentEdge;

    Vertex() : vertexIdx(-1), adjacentEdge(std::set<Edge> ()) {}

    void AppendEdge(const Edge& edge){
        adjacentEdge.insert(edge);
    }

};