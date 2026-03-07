#include <iostream>
using namespace std;

#include "edge.h"
#include "vertex.h"
#include "function.h"
#include "type.h"
#include "file.h"

int main(){
    int numberOfVertex = 0, numberOfEdge = 0, numberOfTreasure = 0;
    vector<Vertex> graph;
    
    cout << "Do you want to load a file?[Y/N]: " << endl;
    string enter;
    while(cin >> enter) {
        if(enter == "Y" || enter == "y"){
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            ReadFile(numberOfVertex, numberOfEdge, numberOfTreasure, graph);
            break;
        }
        else if(enter == "N" || enter == "n"){
            cout << "Please enter the number of vertex, edge, and treasure point: ";
            if(!(cin >> numberOfVertex >> numberOfEdge >> numberOfTreasure)){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input, please retry: ";
                continue;
            }

            graph.resize(4 * numberOfVertex);    
            InitVertexIndexAndTurnCost(graph, numberOfVertex);

            cout << "Please enter the start, end, and the weight of an edge: \n";
            for(int i = 0; i < numberOfEdge; ++i){
                int start, end, direction;
                double weight;
                cin >> start >> end >> weight >> direction;
                Facing facing = IntToFacing(direction);
                ParametersInput(graph, start, end, weight, facing);
            }

            cout << "Please enter the score of the nodes: \n";
            for(int i = 0; i < numberOfTreasure; ++i){
                string input;
                cin >> input;
                pair<int, int> indexAndScore = ParseScoreInput(input);
                TreasureInput(indexAndScore, graph);
            }
            break;
        }
        else{
            cout << "Invalid input, please retry: ";
        }
    }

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