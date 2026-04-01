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

int main(){

    int numberOfVertex = 0;
    vector<Vertex> graph;
    string file_name = "maze.csv";

    ReadCsvFile(numberOfVertex, graph, file_name);

    //TODO: change tryTimes 0/1 to have initial startpoint input
    int tryTimes = 1;
    SetTreasureScore(graph);

    while(true){

        int startPoint = 0, initDir = 0, totalCostLimit = 10000;

        if(tryTimes != 0){
            cout << "Please enter \"startPoint\" , \"total cost limit\"" << endl;
            if(!(cin >> startPoint >> totalCostLimit)){
                cout << "Invalid input format!\n";
                exit(0);
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if(startPoint >= numberOfVertex || startPoint < 0){
                cout << "Invalid start point index\n";
                exit(0);
            }
            if(initDir < 0 || initDir > 3){
                cout << "Invalid initial direction\n";
                exit(0);
            }
        }

        startPoint -= 1;

        for(size_t dir = 0; dir < 4; ++dir){
            if(graph[4 * startPoint + dir].adjacentEdge.size() > 3){
                initDir = dir;
                break;
            }
        }

        std::queue<int> order = Permutate(graph, startPoint, IntToFacing(initDir), totalCostLimit);

        if (order.empty()) {
            std::cout << "There is no remain treasure point on the map. Mission completed" << std::endl;
            break;
        }

        Execute(graph, startPoint, initDir, order);
        if(order.size() == 0) break;

        ++tryTimes;
    }

    return 0;
}