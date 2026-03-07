#include <iostream>
using namespace std;

#include "edge.h"
#include "vertex.h"
#include "function.h"
#include "type.h"
#include "file.h"
#include "print.h"

int main(){
    int numberOfVertex = 0, numberOfEdge = 0, numberOfTreasure = 0;
    vector<Vertex> graph;
    
    cout << "read file (press R) / enter input (press E)" << endl;
    string enter;
    while(cin >> enter) {
        if(enter == "R" || enter == "r") {
            ReadFile(numberOfVertex, numberOfEdge, graph);
            break;
        } else if(enter == "E" || enter == "e") {
            cin >> numberOfVertex >> numberOfEdge >> numberOfTreasure;
            graph.resize(4*numberOfVertex);    
            InitVertexIndexAndTurnCost(graph, numberOfVertex);
            for(int i = 0; i < numberOfEdge; ++i){
                int start, end, direction;
                double weight;
                cin >> start >> end >> weight >> direction;
                Facing facing = IntToFacing(direction);
                ParametersInput(graph, start, end, weight, facing);
            }
            break;
        } else {
            cout << "choose one" << endl;
        }
    };

    cout << "Input node's score";

    for(int i = 0; i < numberOfTreasure; ++i){
        string input;
        cin >> input;
        pair<int, int> indexAndScore = ParseScoreInput(input);
        
    }

//================find a single route part================

    vector<double> distance;
    vector<vector<int>> lastPoint;

    cout << "enter \"startPoint\" > \"initial direction\" > \"endPoint\"" << endl;
    //maybe be let this be a function will make multi-times of algorithm more clear? 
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