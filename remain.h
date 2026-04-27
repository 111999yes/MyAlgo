#pragma once
#include <vector>
#include <queue>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "function.h"
#include "permutation.h"

std::queue<int> PermutateRemainTreasure(std::vector<Vertex>& graph, int startOriIdx, Facing initDir){
    std::vector<int> remainTreasureOriIdx = FindAllTreasureOriIdx(graph, startOriIdx);
    std::vector<std::vector<double>> disBetweenTreasurePoint = CalTreasureDis(graph, remainTreasureOriIdx, startOriIdx, initDir);

    int numberOfRemainTreasure = remainTreasureOriIdx.size();
    // for(int i = 0; i < numberOfRemainTreasure; ++i){
    //     if(i == 0){
    //         std::cout << "i j:";
    //         for(int j = 0; j < numberOfRemainTreasure; ++j){
    //             std::cout << std::setw(5) << remainTreasureOriIdx[j] + 1 << " ";
    //         }
    //         std::cout << std::endl;
    //     }
    //     for(int j = 0; j < numberOfRemainTreasure; ++j){
    //         if(j == 0) std::cout << std::setw(2) << remainTreasureOriIdx[i] + 1 << " : ";
    //         std::cout << std::setw(5) << (disBetweenTreasurePoint[i][j]) << " ";
    //     }
    //     std::cout << std::endl;
    // }
    if(numberOfRemainTreasure <= 1) return std::queue<int>();

    std::queue<int> result;
    int curStartPointIdx = 0;
    std::vector<bool> isVisited(numberOfRemainTreasure, false);
    isVisited[curStartPointIdx] = true;

    int visitedCount = 1;
    while(visitedCount < numberOfRemainTreasure){
        isVisited[curStartPointIdx] = true;
        double curMinDis = INF;
        int endPointIdx = -1;
        for(int i = 0; i < numberOfRemainTreasure; ++i){
            if(isVisited[i] == true) continue;
            if(disBetweenTreasurePoint[curStartPointIdx][i] < curMinDis){
                curMinDis = disBetweenTreasurePoint[curStartPointIdx][i];
                endPointIdx = i;
            }

        }
        if(endPointIdx == -1){
            break;
        }
        else{
            isVisited[curStartPointIdx] = true;
            curStartPointIdx = endPointIdx;
            int baseIdx = remainTreasureOriIdx[endPointIdx] * 4;
            for(int dir = 0; dir < 4; ++dir){
                if(graph[baseIdx + dir].adjacentEdge.size() == 4){
                    result.push(baseIdx + ((dir + 2) % 4));
                    break;
                }
            }
            ++visitedCount;
        }
    }
    return result;
}