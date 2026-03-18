#pragma once
#include <vector>

#include "edge.h"
#include "vertex.h"
#include "edge.h"
#include "function.h"

int DetermineEndRealIdx(const std::vector<Vertex>& graph, const std::vector<double>& distance){
    // TODO: decide the function
    std::vector<double> ratio;
    ratio.assign(graph.size(), 0);

    int endRealIdx = -1;
    double maxRatio = -1.0;

    for(std::size_t i = 0; i < graph.size(); ++i){
        if(graph[i].score <= 0 || distance[i] >= INF || distance[i] <= 1e-8) continue;
        ratio[i] = (double)graph[i].score / distance[i];
        if(maxRatio < ratio[i]){
            maxRatio = ratio[i];
            endRealIdx = i;
        }
    }
    return endRealIdx;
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
    // distance.assign(numberOfRealVertex, INF);
    std::fill(distance.begin(), distance.end(), INF);
    // lastPoint.assign(numberOfRealVertex, std::vector<int> ());
    for(auto& p : lastPoint){
        p.clear();
    }


    dijkstra(graph, distance, lastPoint, startRealIdx);

    allPath.clear();
    std::vector<int> tempPath;

    int endRealIdx = DetermineEndRealIdx(graph, distance);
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

void Execute(std::vector<Vertex>& graph, int start, int initDir) {
    std::vector<double> distance;
    std::vector<std::vector<int>> lastPoint;
    std::vector<std::vector<int>> allPath;
    
    int missionCount = 0;
    int currentStart = start;
    int currentDir = initDir;

    std::cout << "\n========== 自動尋寶任務開始 ==========" << std::endl;
    std::cout << "起點路口: " << currentStart << " | 初始朝向: " << FacingToString(IntToFacing(currentDir)) << std::endl;

    while (true) {

        GoToTreasure(currentStart, currentDir, graph, distance, lastPoint, allPath);

        if (currentStart == -1) {
            std::cout << "\n[訊息] 地圖上已無可抵達的寶藏點。任務結束。" << std::endl;
            break;
        }

        missionCount++;
        std::cout << "\n------------------------------------" << std::endl;
        std::cout << "【任務 #" << missionCount << "】前往目標路口: " << currentStart << std::endl;

        if (!allPath.empty()) {
            const std::vector<int>& path = allPath[0];
            std::vector<Movement> movements = DecideCarMovement(path);
            std::cout << "詳細移動路徑 (位置, 朝向):" << std::endl;
            for (size_t i = 0; i < path.size(); ++i) {
                int nodeIdx = path[i] / 4;
                Facing face = IntToFacing(path[i] % 4);
                std::cout << "  步驟 " << std::setw(2) << i << ": [路口 " << std::setw(2) << nodeIdx << ", 朝向 " << std::setw(5) << FacingToString(face) << "]";
                if (i < movements.size()) {
                    std::cout << " -> 指令: ";
                    switch (movements[i]) {
                        case Movement::MOVE_FORWARD: std::cout << "直行"; break;
                        case Movement::TURN_LEFT:    std::cout << "左轉"; break;
                        case Movement::TURN_RIGHT:   std::cout << "右轉"; break;
                        case Movement::TURN_BACK:    std::cout << "迴轉"; break;
                        default:                     std::cout << "停止"; break;
                    }
                }
                std::cout << std::endl;
            }
        }
    }
    std::cout << "====================================\n" << std::endl;
}