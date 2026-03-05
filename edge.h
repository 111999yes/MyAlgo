#pragma once

#include <iomanip>
#include "type.h"

class Edge{
public:

    double weight;
    int terminal;

    Edge() : weight(0), terminal(0) {}
    Edge(int _weight, int _terminal) : weight(_weight), terminal(_terminal) {}

    friend std::ostream& operator<<(std::ostream& os, Edge edge) {
        os << "Edge [";
        os << "weight : " << std::setw(3) << edge.weight;
        os << ", terminal : " <<  std::setw(3) << edge.terminal << "]";
        return os;
    }

};