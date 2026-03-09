#include "edge.h"
#include "function.h"
#include "parser.h"
#include "type.h"
#include "vertex.h"
#include <iomanip>

std::ostream& operator<<(std::ostream& os, const Edge edge) {
    os << "Edge [";
    os << "weight : " << std::setw(3) << edge.weight;
    os << ", terminal : " <<  std::setw(3) << edge.terminal << "]";
    return os;
}
/*
std::ostream& operator<<(std::ostream& os, const Vertex& vertex) {
    os << "Vertex {" << "\n";
    os << "OriIdx: " << vertex.originalIdx << ",dir: " << vertex.direction << ",RealIdx: " << vertex.vertexRealIdx << std::endl;
    for(auto it = vertex.adjacentEdge.begin(); it != vertex.adjacentEdge.end(); ++it) {
        os << (*it) << (((it+1) == vertex.adjacentEdge.end()) ? " end\n" : " ,\n");
    }
    os << "}\n";
    return os;
}
*/

template <typename T>
void printVector_in_Graph(const std::vector<T>& v) {
    std::cout << "Graph start" << std::endl;
    for(int i = 0; i < v.size(); ++i) {
        print_Vertex(v[i], i);
    }
    std::cout << "Graph end" << std::endl;
}


void print_Vertex(Vertex vertex, int i) {
    std::cout << "Vertex {" << "\n";
    std::cout << "OriIdx: " << i / 4 << ",dir: " << i % 4 << ",RealIdx: " << i << std::endl;
    for(auto it = vertex.adjacentEdge.begin(); it != vertex.adjacentEdge.end(); ++it) {
        std::cout << (*it) << (((it+1) == vertex.adjacentEdge.end()) ? " end\n" : " ,\n");
    }
    std::cout << "}\n";

}