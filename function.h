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

void SetTreasurePointScore(const std::pair<int, int>& indexAndScore, std::vector<Vertex>& graph){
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

std::vector<int> FindAllDeadEndOriIdx(const std::vector<Vertex>& graph){
    std::vector<int> deadEndOriIdx;
    for(size_t i = 0; i < graph.size(); i += 4){
        int externalEdge = 0;
        int oriIdx = i / 4;
        for(int dir = 0; dir < 4; ++dir){
            size_t realIdx = i + dir;
            for(const auto& edge : graph[realIdx].adjacentEdge){
                if(edge.terminal / 4 != oriIdx) ++externalEdge;

            }
        }
        if(externalEdge == 1) deadEndOriIdx.push_back(oriIdx);
    }
    return deadEndOriIdx;
}

std::vector<int> FindAllTreasureOriIdx(const std::vector<Vertex>& graph, int startPoint){
    std::vector<int> treasureOriIdx;
    treasureOriIdx.push_back(startPoint);
    for(std::size_t i = 0; i < graph.size(); i += 4){
        if(graph[i].score != 0 && (int)i / 4 != startPoint) treasureOriIdx.push_back(i / 4);
    }
    return treasureOriIdx;
}

std::vector<std::pair<int, int>> CalRelativePosition(const std::vector<Vertex>& graph, int startPoint){
    std::size_t numberOfVertex = graph.size() / 4;
    std::vector<std::pair<int, int>> relativePositionOfOriIdx(numberOfVertex, {INF, INF});
    relativePositionOfOriIdx[startPoint] = {0, 0};

    int deltaX[4] = {0, 1, 0, -1};
    int deltaY[4] = {-1, 0, 1, 0};
    
    std::queue<int> qOfOriIdx;
    qOfOriIdx.push(startPoint);

    while(!qOfOriIdx.empty()){
        int curOriIdx = qOfOriIdx.front(); qOfOriIdx.pop();
        int curRealIdx = curOriIdx * 4;
        for(int dir = 0; dir < 4; ++dir){
            int realIdx = curRealIdx + dir;
            for(const Edge& edge : graph[realIdx].adjacentEdge){
                int endOriIdx = edge.terminal / 4;
                int endDir = edge.terminal % 4;
                if(endOriIdx != curOriIdx && relativePositionOfOriIdx[endOriIdx].first == INF && relativePositionOfOriIdx[endOriIdx].second == INF){
                    relativePositionOfOriIdx[endOriIdx] = {relativePositionOfOriIdx[curOriIdx].first + deltaX[endDir], relativePositionOfOriIdx[curOriIdx].second + deltaY[endDir]};
                    qOfOriIdx.push(endOriIdx);
                }
            }
        }
    }
    return relativePositionOfOriIdx;
}

void SetTreasureScore(std::vector<Vertex>& graph, int startPoint){
    std::vector<int> treasurePointOriIdx = FindAllDeadEndOriIdx(graph);
    // for(int i = 0; i < treasurePointOriIdx.size(); ++i) std::cout << treasurePointOriIdx[i] << " ";
    // std::cout << std::endl;
    std::vector<std::pair<int, int>> relativePos = CalRelativePosition(graph, startPoint);
    for(int treasureOriIdx : treasurePointOriIdx){

        if(relativePos[treasureOriIdx].first == INF || relativePos[treasureOriIdx].second == INF) continue;
        if(treasureOriIdx == startPoint) continue;

        int manhattanDis = abs(relativePos[treasureOriIdx].first) + abs(relativePos[treasureOriIdx].second);
        SetTreasurePointScore({treasureOriIdx, 30 * manhattanDis}, graph);
        // cout << treasureOriIdx << " " << graph[treasureOriIdx * 4].score << "AAA\n";
    }
}

void AvoidTwoTurn(std::vector<Vertex>& graph, int startPoint){
    std::vector<int> treasureOriIdx = FindAllTreasureOriIdx(graph, startPoint);
    int numberOfTreasure = treasureOriIdx.size();
    for(int i = 1; i < numberOfTreasure; ++i){
        int baseIdx = 4 * treasureOriIdx[i];
        int deadDir = -1;
        for(int dir = 0; dir < 4; ++dir){
            if(graph[baseIdx + dir].adjacentEdge.size() == 4){
                deadDir = (dir + 2) % 4;
            }
        }
        int leftIdx = baseIdx + (deadDir + 3) % 4;
        int rightIdx = baseIdx + (deadDir + 1) % 4;
        for(auto& edge : graph[baseIdx + deadDir].adjacentEdge){
            if(edge.terminal == leftIdx) edge.weight = INF;
            if(edge.terminal == rightIdx) edge.weight = INF;
        }
    }
}