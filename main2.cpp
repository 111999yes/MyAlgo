#include <iostream>
using namespace std;

#include "edge.h"
#include "vertex.h"
#include "function.h"
#include "type.h"
#include "file.h"
#include "algo.h"
#include "print.h"

int main(){
    int numberOfVertex = 0;
    vector<Vertex> graph;

    cout << "Do you want to load a file?[Y/N]: ";
    string input;
    while(getline(cin, input)) {
        if(input == "Y" || input == "y"){
            ReadFile(numberOfVertex, graph);
            break;
        }
        else if(input == "N" || input == "n"){
            cout << "Please enter the number of vertex: ";
            if(!(getline(cin, input))) break;
            stringstream ss(input);
            if(!(ss >> numberOfVertex)){
                cout << "Invalid input, please retry";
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
                TreasureInput(indexAndScore, graph);
            }
            break;
        }
        else{
            cout << "Invalid input, please retry: ";
        }
    }

    printVector_in_Graph(graph);
//================find a single route part================

    vector<double> distance;
    vector<vector<int>> lastPoint;

    cout << "Please enter \"startPoint\" , \"initial direction\" ,and \"endPoint\"" << endl;
    int startPoint, initDir, endPoint;
    if(!(cin >> startPoint >> initDir >> endPoint)){
        cout << "Invalid input format!\n";
        exit(0);
    }
    if(startPoint >= numberOfVertex || startPoint < 0 || endPoint >= numberOfVertex || endPoint < 0){
        cout << "Invalid start or end point index\n";
        exit(0);
    }
    if(initDir < 0 || initDir > 3){
        cout << "Invalid initial direction\n";
        exit(0);
    }

    int startVertexRealIdx = GetVertexRealIdx(startPoint, static_cast<Facing>(initDir));

    dijkstra(graph, distance, lastPoint, startVertexRealIdx);

    vector<vector<int>> allPath;
    vector<int> tempPath;

    int minDistance = INF;
    for(int dir = 0; dir < 4; ++dir){
        int checkIdx = GetVertexRealIdx(endPoint, Facing(dir));
        if(distance[checkIdx] < minDistance){
            minDistance = distance[checkIdx];
        }
    }

    for(int dir = 0; dir < 4; ++dir){
        int endVertexRealIdx = GetVertexRealIdx(endPoint, Facing(dir));
        if(distance[endVertexRealIdx] == minDistance && minDistance != INF){
            tempPath.clear();
            FindAllRoute(lastPoint, endVertexRealIdx, startVertexRealIdx, allPath, tempPath);
        }
    }

    ReverseRoute(allPath);

//==============Output part==============

    for(size_t i = 0; i < allPath.size(); ++i) {
        cout << "最短路徑 #" << i + 1 << ": " << endl;
        for(size_t j = 0; j < allPath[i].size(); ++j) {
            int vIdx = allPath[i][j];
            cout << "路口 " << vIdx / 4 << " (朝向 " << FacingToString(static_cast<Facing>(vIdx%4)) << ")";
            if (j < allPath[i].size() - 1) cout << " -> ";
        }
        cout << " Total cost: " << distance[allPath[i][allPath[i].size() - 1]];
        cout << endl;
    }

    return 0;
}
