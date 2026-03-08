#pragma once
#include <vector>

#include "edge.h"
#include "vertex.h"
#include "edge.h"
#include "function.h"

int DetermineEndRealIdx(const std::vector<Vertex>& graph, const std::vector<double>& distance){
    // TODO: decide the function
    return 0;
}

std::vector<Movement> DecideCarMovement(const std::vector<int>& path){
    size_t numberOfVertexInPath = path.size();
    std::vector<Movement> movements;
    for(size_t i = 0; i < numberOfVertexInPath - 1; ++i){
        int oldIdx = path[i] / 4;
        int oldDir = path[i] % 4;
        int newIdx = path[i + 1] / 4;
        int newDir = path[i + 1] % 4;
        if(oldIdx != newIdx){
            movements.push_back(Movement::MOVE_FORWARD);
        }
        else if(oldDir != newDir){
            if((newDir - oldDir + 4) % 4 == 2) movements.push_back(Movement::TURN_BACK);
            else if((newDir - oldDir + 4) % 4 == 1) movements.push_back(Movement::TURN_RIGHT);
            else if((newDir - oldDir + 4) % 4 == 3) movements.push_back(Movement::TURN_LEFT);
            else movements.push_back(Movement::UNDEFINED);
        }
    }
    return movements;
}

void ClearScore(int endRealIdx, std::vector<Vertex>& graph){
    int baseIdx = 4 * ((int)(endRealIdx / 4));
    for(int dir = 0; dir < 4; ++dir){
        graph[baseIdx + dir].SetupScore(0);
    }
}

void GoToTreasure(int& start, int& direction, std::vector<Vertex>& graph, std::vector<double>& distance, std::vector<std::vector<int>>& lastPoint, std::vector<std::vector<int>>& allPath){
    
    int numberOfRealVertex = graph.size();

    int startRealIdx = GetVertexRealIdx(start, static_cast<Facing>(direction));
    distance.assign(numberOfRealVertex, INF);
    lastPoint.assign(numberOfRealVertex, std::vector<int> ());
    

    dijkstra(graph, distance, lastPoint, startRealIdx);

    allPath.clear();
    std::vector<int> tempPath;

    std::vector<double> ratio; //TODO: double curRatio = -1;
    ratio.assign(graph.size(), 0);

    double maxRatio = -1.0;
    int endRealIdx = -1;
    for(std::size_t i = 0; i < graph.size(); ++i){
        if(graph[i].score <= 0 || distance[i] == 0 || distance[i] >= INF) continue;
        ratio[i] = (double)graph[i].score / distance[i];
        if(maxRatio < ratio[i]){
            maxRatio = ratio[i];
            endRealIdx = i;
        }
    }
    //TODO: make the endRealIdx be decided by the function
    // int endRealIdx = DetermineEndRealIdx(graph, distance);
    if(endRealIdx != -1){
        FindAllRoute(lastPoint, endRealIdx, startRealIdx, allPath, tempPath);
        ReverseRoute(allPath);
        ClearScore(endRealIdx, graph);
        start = endRealIdx / 4;
        direction = endRealIdx % 4;
    }
    else{
        start = -1;
    }
}

void Execute(std::vector<Vertex>& graph, int start, int initDir){
    std::vector<double> distance;
    std::vector<std::vector<int>> lastPoint;
    std::vector<std::vector<int>> allPath;
    while(true){
        GoToTreasure(start, initDir, graph, distance, lastPoint, allPath);
        if(start == -1) break;
    }
}