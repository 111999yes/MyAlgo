#include <iostream>
using namespace std;

#include "edge.h"
#include "vertex.h"
#include "function.h"
#include "type.h"

int main(){
    int numberOfVertex, numberOfEdge;
    cin >> numberOfVertex >> numberOfEdge;

    vector<Vertex> graph(4 * numberOfVertex);
    InitVertexIndexAndTurnCost(graph, numberOfVertex);
    for(int i = 0; i < numberOfEdge; ++i){
        int start, end, direction;
        double weight;
        cin >> start >> end >> weight >> direction;
        Facing facing = IntToFacing(direction);
        ParametersInput(graph, start, end, weight, facing);
        // int startRealIdx = GetVertexRealIdx(start, facing);
        // int endRealIdx = GetVertexRealIdx(end, facing);
        // graph[startRealIdx].AppendEdge(Edge(weight, endRealIdx));
        // int OPS_startRealIdx = GetVertexRealIdx(start, (Facing)(((int)facing + 2) % 4));
        // int OPS_endRealIdx = GetVertexRealIdx(end, (Facing)(((int)facing + 2) % 4));
        // graph[OPS_endRealIdx].AppendEdge(Edge(weight, OPS_startRealIdx));
    }

    vector<double> distance;
    vector<vector<int>> lastPoint;

    int startPoint, initDir, endPoint;
    if(!(cin >> startPoint >> initDir >> endPoint)){
        cout << "Invalid input format!\n";
        return 0;
    }

    int startVertexRealIdx = GetVertexRealIdx(startPoint, Facing(initDir));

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

    for(size_t i = 0; i < allPath.size(); ++i) {
        cout << "最短路徑 #" << i + 1 << ": " << endl;
        for(size_t j = 0; j < allPath[i].size(); ++j) {
            int vIdx = allPath[i][j];
            cout << "路口 " << vIdx / 4 << " (朝向 " << vIdx % 4 << ")";
            if (j < allPath[i].size() - 1) cout << " -> ";
        }
        cout << " Total cost: " << distance[allPath[i][allPath[i].size() - 1]];
        cout << endl;
    }

    return 0;
}