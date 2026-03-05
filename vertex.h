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

    friend std::ostream& operator<<(std::ostream& os, Vertex& vertex) {
        os << "Vertex {" << "\n";
        os << std::left << "[" << std::setw(9) << "oriIdx" << std::setw(9) << "dir" << std::setw(9) << "RealIdx" << "]" << std::endl;
        os << "[" << std::setw(9) << vertex.originalIdx << std::setw(9) << vertex.direction << std::setw(9) << vertex.vertexRealIdx << "]" << std::endl;
        for(auto it = vertex.adjacentEdge.begin(); it != vertex.adjacentEdge.end(); ++it) {
            os << (*it) << (((it+1) == vertex.adjacentEdge.end()) ? " end\n" : " ,\n");
        }
        os << "}\n";
        return os;
    }
};