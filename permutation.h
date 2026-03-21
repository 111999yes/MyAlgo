#pragma once
#include <vector>
#include <queue>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "function.h"
#include "parser.h"

std::vector<std::vector<double>> CalTreasureDis(const std::vector<Vertex>& graph, int startPoint, Facing initDir){
    std::vector<int> treasureOriIdx;
    treasureOriIdx.push_back(startPoint);
    for(std::size_t i = 0; i < graph.size(); i += 4){
        if(graph[i].score != 0 && i / 4 != startPoint){
            treasureOriIdx.push_back(i / 4);
        }
    }

    int numOfTreasure = treasureOriIdx.size();
    std::vector<std::vector<double>> distanceBetweenTreasure(numOfTreasure, std::vector<double>(numOfTreasure, INF));
    std::vector<double> dBuffer(graph.size());
    
    for(int i = 0; i < numOfTreasure; ++i){
        int curTreasureRealIdx = treasureOriIdx[i] * 4;
        int startRealIdx = 0;
        if(i == 0){
            startRealIdx = GetVertexRealIdx(startPoint, initDir);
        }
        else{
            for(int dir = 0; dir < 4; ++dir){
                if(graph[curTreasureRealIdx + dir].adjacentEdge.size() == 4){
                    startRealIdx = curTreasureRealIdx + ((dir + 2) % 4);
                    break;
                }
            }
        }
        
        dijkstra(graph, dBuffer, startRealIdx);
        
        for(int j = 0; j < numOfTreasure; ++j){
            if(i == j){
                distanceBetweenTreasure[i][j] =0;
                continue;
            }
            int targetOriIdx = treasureOriIdx[j];
            double minDis = INF;
            for(int dir = 0; dir < 4; ++dir){
                int targetRealIdx = targetOriIdx * 4 + dir;
                minDis = std::min(minDis, dBuffer[targetRealIdx]);
            }
            distanceBetweenTreasure[i][j] = minDis;
        }
    }
    return distanceBetweenTreasure;
}

std::queue<int> Permutate(const std::vector<Vertex>& graph, const std::vector<std::vector<double>>& distance){
    std::queue<int> endRealIdx;
    //TODO:
    //DP to find the order of the treasure point(Real index i.e. including facing)
    endRealIdx.push(45);
    endRealIdx.push(35);
    endRealIdx.push(9);
    return endRealIdx;
}