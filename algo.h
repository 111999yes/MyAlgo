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

void GoToTreasure(int& start, int endPoint, int& direction, const std::vector<Vertex>& graph, std::vector<double>& distance, std::vector<std::vector<int>>& lastPoint, std::vector<std::vector<int>>& allPath){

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

void Execute(std::vector<Vertex>& graph, int start, int initDir, int&endRealIdx, std::queue<int>& order, std::vector<std::pair<int, int>>& totalPath, int& curStepIndex){
    std::vector<double> distance;
    std::vector<std::vector<int>> lastPoint;
    std::vector<std::vector<int>> allPath;
    
    int missionCount = 0;
    int currentStart = start;
    int currentDir = initDir;

    std::cout << "\n========== Auto Treasure Hunt Started ==========" << std::endl;
    std::cout << "Start Node: " << currentStart + 1 << " | Initial Facing: " << FacingToString(IntToFacing(currentDir)) << std::endl;

    while (true) {

        if (order.size() == 0){
            std::cout << "[message] There is no remain treasure point on the map. Mission completed\n" << std::endl;
            break;
        }

        int curEndPoint = order.front();
        endRealIdx = curEndPoint;
        order.pop();

        GoToTreasure(currentStart, curEndPoint, currentDir, graph, distance, lastPoint, allPath);

        missionCount++;
        std::cout << "====================================" << std::endl;
        std::cout << "[Mission #" << missionCount << "] Heading to target node: " << currentStart + 1 << std::endl;

        if (!allPath.empty()) {

            const std::vector<int>& path = allPath[0];
            std::vector<Movement> movements = DecideCarMovement(path);
            std::cout << "Detailed Movement Path (Location, Facing):" << std::endl;

            for (size_t i = 0; i < path.size() - 1; ++i) {

                Movement curMove = (i < movements.size()) ? movements[i] : Movement::UNDEFINED;

                
                int nodeIdx = path[i] / 4 + 1;
                Facing face = IntToFacing(path[i] % 4);
                if((curMove == Movement::TURN_BACK || curMove == Movement::TURN_LEFT || curMove == Movement::TURN_RIGHT) && (i + 1) < path.size())
                    ++i;
                
                std::cout << "  Step " << std::setw(2) << std::left << ++curStepIndex << ": [Node: " << std::setw(2) << nodeIdx << ", Facing: " << std::setw(5) << FacingToString(face) << "]";
                totalPath.push_back({nodeIdx - 1, static_cast<int>(face)});
                if (i < movements.size()){
                    std::cout << " -> Command: ";
                    switch (curMove) {
                        case Movement::MOVE_FORWARD: std::cout << "Forward"; break;
                        case Movement::TURN_LEFT:    std::cout << "Turn-Left"; break;
                        case Movement::TURN_RIGHT:   std::cout << "Turn-Right"; break;
                        case Movement::TURN_BACK:    std::cout << "U-Turn"; break;
                        default:                     std::cout << "Stop"; break;
                    }
                }
                std::cout << std::endl;
            }
            std::cout << "Submission complete." << std::endl;
        }
        
        ClearScore(curEndPoint, graph);
        std::cout << "====================================\n" << std::endl;
    }
}

void GenTotalPath(std::vector<Vertex>& graph, int startPoint, int initDir, int& endRealIdx,  std::queue<int>& order, std::vector<std::pair<int, int>>& totalPath){
    
    int curStepIndex = 0;
    totalPath.clear();
    if (order.empty()) {
        std::cout << "There is no remain treasure point on the map. Mission completed" << std::endl;
        return;
    }
    Execute(graph, startPoint, initDir, endRealIdx, order, totalPath, curStepIndex);
}

void ClearScoreBeforeIndex(int totalIndex, std::vector<Vertex>& graph, std::vector<std::pair<int, int>>& totalPath){
    SetTreasureScore(graph, totalPath[totalIndex].first);

    //will not clear the score of total index
    for(int i = 0; i < totalIndex; ++i){
        int vertexRealIndex = totalPath[i].first * 4;
        ClearScore(vertexRealIndex, graph);
    }
}