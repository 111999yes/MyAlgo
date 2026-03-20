#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <algorithm>

#include "edge.h"
#include "vertex.h"
#include "type.h"

int GetVertexRealIdx(int originalIdx, Facing facing){
    return (4 * originalIdx + int(facing));
}

void ParametersInput(std::vector<Vertex>& graph, const Parameters& parameters){
    int start = parameters.start;
    int end = parameters.end;
    if(start >= end) return;
    double weight = parameters.weight;
    Facing facing = IntToFacing(parameters.direction);

    int startRealIdx = GetVertexRealIdx(start, facing);
    int endRealIdx = GetVertexRealIdx(end, facing);
    graph[startRealIdx].AppendEdge(Edge(weight, endRealIdx));
    int OPS_startRealIdx = GetVertexRealIdx(start, (Facing)(((int)facing + 2) % 4));
    int OPS_endRealIdx = GetVertexRealIdx(end, (Facing)(((int)facing + 2) % 4));
    graph[OPS_endRealIdx].AppendEdge(Edge(weight, OPS_startRealIdx));
}

void ParametersInput(std::vector<Vertex>& graph, int start, int end, double weight, Facing facing){
    if(start >= end) return;
    int startRealIdx = GetVertexRealIdx(start, facing);
    int endRealIdx = GetVertexRealIdx(end, facing);
    graph[startRealIdx].AppendEdge(Edge(weight, endRealIdx));
    int OPS_startRealIdx = GetVertexRealIdx(start, (Facing)(((int)facing + 2) % 4));
    int OPS_endRealIdx = GetVertexRealIdx(end, (Facing)(((int)facing + 2) % 4));
    graph[OPS_endRealIdx].AppendEdge(Edge(weight, OPS_startRealIdx));
}

void TreasureInput(const std::pair<int, int>& indexAndScore, std::vector<Vertex>& graph){
    for(int dir = 0; dir < 4; ++dir){
        graph[indexAndScore.first * 4 + dir].SetupScore(indexAndScore.second);
    }
}

void InitVertexIndexAndTurnCost(std::vector<Vertex>& graph, int numberOfVertex){
    for(int originalIdx = 0; originalIdx < numberOfVertex; ++originalIdx){
        int baseIdx = 4 * originalIdx;
        for(int dir = 0; dir < 4; ++dir){
            int vertexRealIdx = baseIdx + dir;
            
            graph[vertexRealIdx].AppendEdge(Edge(Constant::Right_Turn_Cost, baseIdx + ((dir + 1) % 4)));
            graph[vertexRealIdx].AppendEdge(Edge(Constant::Left_Turn_Cost, baseIdx + ((dir + 3) % 4)));
            graph[vertexRealIdx].AppendEdge(Edge(Constant::Back_Turn_Cost, baseIdx + ((dir + 2) % 4)));
        }
    }
}


//dir 表示車子在這個點上面朝向的方位
//0:北 1:東 2:南 3:西
/*

            |      |
            |      |
            |      |
            |      |
            |      |
            |  A0  |
-------------      -------------
           A3      A1
-------------      -------------
            |  A2  |
            |      |
            |      |
            |      |
            |      |
            |      |

*/

void dijkstra(const std::vector<Vertex>& graph, std::vector<double>& distance, std::vector<std::vector<int>>& lastPoint, int startRealIdx){
    int totalVertex = graph.size();
    distance.assign(totalVertex, INF);
    lastPoint.assign(totalVertex, std::vector<int>({}));

    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;

    distance[startRealIdx] = 0;
    pq.push({0, startRealIdx});

    while(!pq.empty()){
        double dis = pq.top().first;
        int curVertexRealIdx = pq.top().second;
        pq.pop();

        if(dis > distance[curVertexRealIdx]) continue;

        for(const auto& edge : graph[curVertexRealIdx].adjacentEdge){
            double weight = edge.weight;
            int terminal = edge.terminal;
            if(distance[curVertexRealIdx] + weight < distance[terminal]){
                distance[terminal] = distance[curVertexRealIdx] + weight;
                lastPoint[terminal].clear();
                lastPoint[terminal].push_back(curVertexRealIdx);
                pq.push({distance[terminal], terminal});
            }
            else if(distance[curVertexRealIdx] + weight == distance[terminal]){
                lastPoint[terminal].push_back(curVertexRealIdx);
            }
        }    
    }

}

void dijkstra(const std::vector<Vertex>& graph, std::vector<double>& distance, int startRealIdx){
    int totalVertex = graph.size();
    distance.assign(totalVertex, INF);

    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;

    distance[startRealIdx] = 0;
    pq.push({0, startRealIdx});

    while(!pq.empty()){
        double dis = pq.top().first;
        int curVertexRealIdx = pq.top().second;
        pq.pop();

        if(dis > distance[curVertexRealIdx]) continue;

        for(const auto& edge : graph[curVertexRealIdx].adjacentEdge){
            double weight = edge.weight;
            int terminal = edge.terminal;
            if(distance[curVertexRealIdx] + weight < distance[terminal]){
                distance[terminal] = distance[curVertexRealIdx] + weight;
                pq.push({distance[terminal], terminal});
            }
        }    
    }

}

void FindAllRoute(const std::vector<std::vector<int>>& lastPoint, int curVertexRealIdx, int startVertexRealIdx, std::vector<std::vector<int>>& allPath, std::vector<int>& tempPath){
    if(tempPath.empty()) tempPath.push_back(curVertexRealIdx);
    if(curVertexRealIdx == startVertexRealIdx){
        allPath.push_back(tempPath);
        return;
    }
    for(int prevPoint : lastPoint[curVertexRealIdx]){
        tempPath.push_back(prevPoint);
        FindAllRoute(lastPoint, prevPoint, startVertexRealIdx, allPath, tempPath);
        tempPath.pop_back();
    }
}

void ReverseRoute(std::vector<std::vector<int>>& allPath){
    for(auto& route : allPath){
        reverse(route.begin(), route.end());
    }
}