#pragma once

#include <iomanip>
#include "type.h"

class Edge{
public:

    double weight;
    int terminal;

    Edge() : weight(0), terminal(0) {}
    Edge(double _weight, int _terminal) : weight(_weight), terminal(_terminal) {}

    friend std::ostream& operator<<(std::ostream& os, const Edge& edge);

};