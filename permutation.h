#pragma once
#include <vector>
#include <queue>

#include "type.h"
#include "edge.h"
#include "vertex.h"
#include "function.h"
#include "parser.h"

std::vector<int> FindAllTreasureOriIdx(const std::vector<Vertex>& graph, int startPoint){
    std::vector<int> treasureOriIdx;
    treasureOriIdx.push_back(startPoint);
    for(std::size_t i = 0; i < graph.size(); i += 4){
        if(graph[i].score != 0 && (int)i / 4 != startPoint) treasureOriIdx.push_back(i / 4);
    }
    return treasureOriIdx;
}

std::vector<std::vector<double>> CalTreasureDis(const std::vector<Vertex>& graph, const std::vector<int>& treasureOriIdx, int startPoint, Facing initDir){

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
                distanceBetweenTreasure[i][j] = 0;
                continue;
            }
            int targetOriIdx = treasureOriIdx[j];
            double minDis = INF;
            for(int dir = 0; dir < 4; ++dir){
                int targetRealIdx = targetOriIdx * 4 + dir;
                minDis = std::min(minDis, dBuffer[targetRealIdx]);
            }
            if(i != 0) minDis = std::max(minDis - (Constant::Edge_Walking_Cost), 0.0);
            distanceBetweenTreasure[i][j] = minDis;
        }
    }
    return distanceBetweenTreasure;
}

std::queue<int> Permutate(const std::vector<Vertex>& graph, int startPoint, Facing initDir, double totalCostLimit){
    std::vector<int> treasureOriIdx = FindAllTreasureOriIdx(graph, startPoint);
    std::vector<std::vector<double>> distanceBetweenTreasure = CalTreasureDis(graph, treasureOriIdx, startPoint, initDir);
    
    int numberOfTreasure = treasureOriIdx.size();
    // for(int i = 0; i < numberOfTreasure; ++i){
    //     if(i == 0){
    //         std::cout << "i j:";
    //         for(int j = 0; j < numberOfTreasure; ++j){
    //             std::cout << std::setw(5) << treasureOriIdx[j] + 1 << " ";
    //         }
    //         std::cout << std::endl;
    //     }
    //     for(int j = 0; j < numberOfTreasure; ++j){
    //         if(j == 0) std::cout << std::setw(2) << treasureOriIdx[i] + 1 << " : ";
    //         std:cout << std::setw(5) << (distanceBetweenTreasure[i][j]) << " ";
    //     }
    //     std::cout << std::endl;
    // }
    if(numberOfTreasure <= 1) return std::queue<int>();

    int totalMask = 1 << numberOfTreasure;

    std::vector<std::vector<double>> dp(totalMask, std::vector<double>(numberOfTreasure, INF));
    std::vector<std::vector<int>> parent(totalMask, std::vector<int>(numberOfTreasure, -1));

    dp[1][0] = 0;

    for(int mask = 0; mask < totalMask; ++mask){
        for(int i = 0; i < numberOfTreasure; ++i){
            if(!(mask & (1 << i)) || dp[mask][i] == INF) continue;

            for(int next = 0; next < numberOfTreasure; ++next){
                if(!(mask & (1 << next))){
                    int nextMask = mask | (1 << next);
                    double newDis = dp[mask][i] + distanceBetweenTreasure[i][next];
                    
                    if(newDis < dp[nextMask][next] && dp[nextMask][next] - newDis > 1e-8){
                        dp[nextMask][next] = newDis;
                        parent[nextMask][next] = i;
                    }
                }
            }
        }
    }

    int bestLastIdx = -1;
    int bestMask = -1;
    int maxScore = -1;
    double minDisForMaxScore = INF;

    for(int mask = 0; mask < totalMask; ++mask){
        int currentScore = 0;
        for(int bit = 0; bit < numberOfTreasure; ++bit){
            if(mask & (1 << bit)){
                int realIdx = treasureOriIdx[bit] * 4;
                currentScore += graph[realIdx].score;
            }
        }

        for(int i = 0; i < numberOfTreasure; ++i){
            if(mask & (1 << i) && dp[mask][i] <= totalCostLimit){
                if(currentScore > maxScore){
                    maxScore = currentScore;
                    bestMask = mask;
                    bestLastIdx = i;
                    minDisForMaxScore = dp[mask][i];
                }
                else if(currentScore == maxScore && (minDisForMaxScore - dp[mask][i]) > 1e-8){
                    bestLastIdx = i;
                    minDisForMaxScore = dp[mask][i];
                    bestMask = mask;
                }
                else if(currentScore == maxScore && std::abs(dp[mask][i] - minDisForMaxScore) < 1e-8 && bestLastIdx != -1 && graph[treasureOriIdx[i] * 4].score < graph[treasureOriIdx[bestLastIdx] * 4].score){
                    bestLastIdx = i;
                    bestMask = mask;
                }
            }
        }
    }

    // for(int p = 0; p < treasureOriIdx.size(); ++p){
    //     std::cout << p << " " << dp[bestMask][p] << "\n";
    // }
    // std::cout << std::endl;
    // std::cout << dp[bestMask][bestLastIdx] << "|||\n";
    // std::cout << dp[bestMask][2] << "|||\n";
    // std::cout << bestLastIdx << "AA\n";
    // std::cout << graph[48].score << "|||\n";
    // std::cout << graph[0].score << "|||\n";
    // std::cout << graph[1].score << "|||\n";
    // std::cout << graph[2].score << "|||\n";
    // std::cout << graph[3].score << "|||\n";

    std::vector<int> pathOrder;
    int curMask = bestMask;

    while(bestLastIdx != -1){
        pathOrder.push_back(treasureOriIdx[bestLastIdx]);
        int prevLastIdx = parent[curMask][bestLastIdx];
        curMask ^= (1 << bestLastIdx);
        bestLastIdx = prevLastIdx;
    }

    std::reverse(pathOrder.begin(), pathOrder.end());
    if(!pathOrder.empty() && pathOrder[0] == startPoint){
        pathOrder.erase(pathOrder.begin());
    }

    std::queue<int> endRealIdx;
    for(int oriIdx : pathOrder){
        int baseIdx = 4 * oriIdx;
        for(int dir = 0; dir < 4; ++dir){
            if(graph[baseIdx + dir].adjacentEdge.size() == 4){
                endRealIdx.push(baseIdx + (dir + 2) % 4);
                break;
            }
        }
    }
    return endRealIdx;
}