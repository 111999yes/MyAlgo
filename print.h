#include "edge.h"
#include "function.h"
#include "parser.h"
#include "type.h"
#include "vertex.h"
#include <iomanip>

void printEdge(Edge& edge) {
    std::cout << "Edge [";
    std::cout << "weight : " << std::setw(3) << edge.weight;
    std::cout << ", terminal : " <<  std::setw(3) << edge.terminal << "]";
}

void printVertex(Vertex& vertex) {
    std::cout << "Vertex {" << "\n";
    std::cout << std::left << "[" << std::setw(9) << "oriIdx" << std::setw(9) << "dir" << std::setw(9) << "RealIdx" << "]" << std::endl;
    std::cout << "[" << std::setw(9) << vertex.originalIdx << std::setw(9) << vertex.direction << std::setw(9) << vertex.vertexRealIdx << "]" << std::endl;
    for(auto it = vertex.adjacentEdge.begin(); it != vertex.adjacentEdge.end(); ++it) {
        std::cout << (*it) << (((it+1) == vertex.adjacentEdge.end()) ? " end\n" : " ,\n");
    }
    std::cout << "}\n";
}

template <typename T>
void printVector_in_Graph(std::vector<T>& v) {
    std::cout << "Graph start" << std::endl;
    for(auto it = v.begin(); it != v.end(); ++it) {
        std::cout << (*it);
    }
    std::cout << "Graph end" << std::endl;

}