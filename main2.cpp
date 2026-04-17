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
            cout << "Please input the file name: \n";
            string fileName;
            getline(cin, fileName);
            ReadCsvFile(numberOfVertex, graph, fileName);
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

    SetTreasureScore(graph, 0);

    vector<pair<int, int>> totalPath;

    int startPoint = 1, initDir = 0, totalCostLimit = 10000;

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

    startPoint -= 1;

    for(size_t dir = 0; dir < 4; ++dir){
        if(graph[4 * startPoint + dir].adjacentEdge.size() > 3){
            initDir = dir;
            break;
        }
    }

    std::queue<int> order = Permutate(graph, startPoint, IntToFacing(initDir), totalCostLimit);
    cout << graph[0].score << endl;

    GenTotalPath(graph, startPoint, initDir, order, totalPath);

    while(true){
        cout << "Do you want to restart [Y/N]: \n";
        string response;
        getline(cin, response);
        string userResponse = Upper(response);
        if(userResponse == "YES" || userResponse == "Y"){
            int totalIndex, remainCost;
            cout << "Please enter the total index: (1-based)\n";
            cin >> totalIndex;
            cout << "Please enter the remain cost: \n";
            cin >> remainCost;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            totalIndex -= 1;    //change total index back to 0-based
            startPoint = totalPath[totalIndex].first;
            initDir = totalPath[totalIndex].second;
            ClearScoreBeforeIndex(totalIndex, graph, totalPath);
            cout << graph[0].score << endl;
            order = Permutate(graph, startPoint, IntToFacing(initDir), remainCost);
            cout << order.front() << " " << order.size() << endl;
            GenTotalPath(graph, startPoint, initDir, order, totalPath);
        }
        else{
            break;
        }
    }

    return 0;
}