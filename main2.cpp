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
                TreasureInput(indexAndScore, graph);
            }
            break;
        }
        else{
            cout << "Invalid input, please retry: ";
        }
    }

    //printVector_in_Graph(graph);

    while(true){

        cout << "Please enter \"startPoint\" , \"initial direction\" , \"total cost limit\"" << endl;
        int startPoint, initDir, totalCostLimit;
        if(!(cin >> startPoint >> initDir >> totalCostLimit)){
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

        std::queue<int> order = Permutate(graph, startPoint, IntToFacing(initDir), totalCostLimit);

        if (order.empty()) {
            std::cout << "地圖上已無剩餘寶藏點，程式終止。" << std::endl;
            break;
        }

        Execute(graph, startPoint, initDir, order);
        if(order.size() == 0) break;
    }

    return 0;
}