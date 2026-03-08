#pragma once
#include <vector>

#include "edge.h"
#include "vertex.h"
#include "edge.h"
#include "function.h"

void GoToTreasure(int start, int direction, const std::vector<Vertex>& graph, std::vector<double>& distance, std::vector<std::vector<int>>& lastPoint){
    
    int numberOfRealVertex = graph.size();

    int startRealIdx = GetVertexRealIdx(start, static_cast<Facing>(direction));
    distance.assign(numberOfRealVertex, INF);
    lastPoint.assign(numberOfRealVertex, std::vector<int> ());
    

    dijkstra(graph, distance, lastPoint, startRealIdx);

    std::vector<std::vector<int>> allPath; //  allPath.clear();
    std::vector<int> tempPath; // tmepPath.clear();

    std::vector<double> ratio;
    ratio.assign(graph.size(), 0);

    double maxRatio = -1.0;
    int endRealIdx = -1;
    for(int i = 0; i < graph.size(); ++i){
        if(distance[i] == 0) continue;
        if(distance[i] >= INF) continue;
        ratio[i] = (double)graph[i].score / distance[i];
        if(maxRatio < ratio[i]){
            maxRatio = ratio[i];
            endRealIdx = i;
        }
    }
    if(endRealIdx != -1){
        FindAllRoute(lastPoint, endRealIdx, startRealIdx, allPath, tempPath);
        ReverseRoute(allPath);
    }
}