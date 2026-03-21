#pragma once
#include <vector>

#include "edge.h"
#include "vertex.h"
#include "edge.h"
#include "function.h"
#include "permutation.h"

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

void GoToTreasure(int& start, int endPoint, int& direction, std::vector<Vertex>& graph, std::vector<double>& distance, std::vector<std::vector<int>>& lastPoint, std::vector<std::vector<int>>& allPath){

    int numberOfRealVertex = graph.size();

    int startRealIdx = GetVertexRealIdx(start, static_cast<Facing>(direction));
    std::fill(distance.begin(), distance.end(), INF);
    for(auto& p : lastPoint){
        p.clear();
    }


    dijkstra(graph, distance, lastPoint, startRealIdx);

    allPath.clear();
    std::vector<int> tempPath;

    FindAllRoute(lastPoint, endPoint, startRealIdx, allPath, tempPath);
    ReverseRoute(allPath);
    start = endPoint / 4;
    direction = endPoint % 4;
}

void Execute(std::vector<Vertex>& graph, int start, int initDir, std::queue<int>& order){
    std::vector<double> distance;
    std::vector<std::vector<int>> lastPoint;
    std::vector<std::vector<int>> allPath;
    
    int missionCount = 0;
    int currentStart = start;
    int currentDir = initDir;

    std::cout << "\n========== 自動尋寶任務開始 ==========" << std::endl;
    std::cout << "起點路口: " << currentStart << " | 初始朝向: " << FacingToString(IntToFacing(currentDir)) << std::endl;

    while (true) {

        if (order.size() == 0){
            std::cout << "\n[訊息] 地圖上已無可抵達的寶藏點。任務結束。" << std::endl;
            break;
        }

        int curEndPoint = order.front();

        GoToTreasure(currentStart, curEndPoint, currentDir, graph, distance, lastPoint, allPath);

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
        std::string restartInput;
        std::cout << "Do you want to restart [Y/N]: ";
        std::getline(std::cin, restartInput);
        if(restartInput == "Y" || restartInput == "y"){
            std::string reachEndInput;
            std::cout << "Reach end [Y/N]: ";
            std::getline(std::cin, reachEndInput);
            if(reachEndInput == "Y" || reachEndInput == "y") ClearScore(curEndPoint, graph);
            return;
        }
        
        ClearScore(curEndPoint, graph);
        order.pop();

    }
    std::cout << "====================================\n" << std::endl;
}