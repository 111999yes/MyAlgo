#include <iostream>
using namespace std;

#include "edge.h"
#include "vertex.h"
#include "function.h"
#include "type.h"
#include "file.h"
#include "algo.h"
#include "print.h"
#include "csvfile.h"

void BFS(const std::vector<Vertex>& graph, std::vector<double>& distance, std::vector<std::vector<int>>& lastPoint, int startRealIdx);

int main(){

    int numberOfVertex = 0;
    vector<Vertex> graph;

    cout << "Do you want to load a file?[Y/N]: \n";
    string input;
    while(getline(cin, input)) {
        if(input == "Y" || input == "y"){
            ReadCsvFile(numberOfVertex, graph);
            break;
        }
        else if(input == "N" || input == "n"){
            cout << "Please enter the number of vertex: \n";
            if(!(getline(cin, input))) break;
            stringstream ss(input);
            if(!(ss >> numberOfVertex)){
                cout << "Invalid input, please retry\n";
                continue;
            }

            graph.assign(4 * numberOfVertex, Vertex());
            InitVertexIndexAndTurnCost(graph, numberOfVertex);

            cout << "Please enter the information of adjacent edges of vertexs: \n";
            while(true){
                if(!(getline(cin, input))) break;
                if(isFinish(input)) break;
                vector<Parameters> lineResult = ParseEdgeInput(input);
                for(auto& parameter : lineResult){
                    ParametersInput(graph, parameter);
                }
            }

            cout << "Please enter the score of the vertexs: \n";
            while(true){
                if(!getline(cin, input)) break;
                if(isFinish(input)) break;
                pair<int, int> indexAndScore = ParseScoreInput(input);
                SetTreasurePointScore(indexAndScore, graph);
            }
            break;
        }
        else{
            cout << "Invalid input, please retry: ";
        }
    }

    int startNode, endNode;
    cout << "start node: ";
    cin >> startNode;
    startNode -= 1;
    cout << "end node: ";
    cin >> endNode;
    endNode -= 1;

    int initDir = 0, endDir = 0;

    for(size_t dir = 0; dir < 4; ++dir){
        if(graph[4 * startNode + dir].adjacentEdge.size() > 3){
            initDir = dir;
            break;
        }
    }

    for(size_t dir = 0; dir < 4; ++dir){
        if(graph[4 * endNode + dir].adjacentEdge.size() > 3){
            endDir = (dir + 2) % 4;
            break;
        }
    }

    vector<double> distance;
    vector<vector<int>> lastPoint;
    int startRealIdx = 4 * startNode + initDir;
    int endRealIdx = 4 * endNode + endDir;

    BFS(graph, distance, lastPoint, startRealIdx);

    vector<vector<int>> allPath;
    vector<int> tempPath;
    FindAllRoute(lastPoint, endRealIdx, startRealIdx, allPath, tempPath);
    ReverseRoute(allPath);
    if (distance[endRealIdx] == INF) {
        cout << "\n[錯誤] 找不到從節點 " << startNode + 1 << " 到節點 " << endNode + 1 << " 的路徑。" << endl;
    }
    else {
        cout << "\n====================================" << endl;
        cout << "最短路徑分析結果" << endl;
        cout << "總代價 (Total Cost): " << distance[endRealIdx] << endl;
        cout << "找到的最短路徑數量: " << allPath.size() << endl;
        cout << "====================================" << endl;

        for (size_t i = 0; i < allPath.size(); ++i) {
            cout << "\n路徑方案 " << i + 1 << ":" << endl;
            const vector<int>& path = allPath[i];
            
            // 呼叫 algo.h 中的 DecideCarMovement 轉換為機器人指令
            vector<Movement> movements = DecideCarMovement(path);

            for (size_t j = 0; j < path.size(); ++j) {
                int nodeIdx = path[j] / 4 + 1; // 轉回 1-based 節點編號
                Facing face = IntToFacing(path[j] % 4);
                
                cout << "  步驟 " << setw(2) << j << ": [節點: " << setw(2) << nodeIdx 
                     << ", 朝向: " << left << setw(6) << FacingToString(face) << "]";
                
                // 輸出到達此節點後需要做的動作
                if (j < movements.size()) {
                    cout << " -> 指令: ";
                    switch (movements[j]) {
                        case Movement::MOVE_FORWARD: cout << "前進 (Forward)"; break;
                        case Movement::TURN_LEFT:    cout << "左轉 (Turn-Left)"; break;
                        case Movement::TURN_RIGHT:   cout << "右轉 (Turn-Right)"; break;
                        case Movement::TURN_BACK:    cout << "迴轉 (U-Turn)"; break;
                        default:                     cout << "停止 (Stop)"; break;
                    }
                }
                cout << endl;
            }
            cout << "------------------------------------" << endl;
        }
    }

    return 0;
}

void BFS(const std::vector<Vertex>& graph, std::vector<double>& distance, std::vector<std::vector<int>>& lastPoint, int startRealIdx){
    int totalVertex = graph.size();
    distance.assign(totalVertex, INF);
    lastPoint.assign(totalVertex, std::vector<int>({}));

    queue<int> q;

    distance[startRealIdx] = 0;
    q.push(startRealIdx);

    while(!q.empty()){
        int cur = q.front(); q.pop();
        for(const auto& edge : graph[cur].adjacentEdge){
            if(distance[edge.terminal] == INF){
                distance[edge.terminal] = distance[cur] + 1;
                lastPoint[edge.terminal].push_back(cur);
                q.push(edge.terminal);
            }
        }
    }

}