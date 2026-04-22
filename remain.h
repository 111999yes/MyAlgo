#pragma once
#include <vector>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "function.h"

std::vector<int> PermutateRemainTreasure(std::vector<Vertex>& graph, int startOriIdx, int initDir){
    vector<int> remainTreasureOriIdx = FindAllTreasureOriIdx(graph, startOriIdx);
    
}