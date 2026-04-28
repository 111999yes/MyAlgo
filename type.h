#pragma once
#include <iostream>

const int INF = 1e9;

// score: 1260, time: 63042.7, speed: 240
// class Constant{
// public:

//     static constexpr double Left_Turn_Cost = 370.0;
//     static constexpr double Right_Turn_Cost = 339.4;
//     static constexpr double Back_Turn_Cost = 841.0;
//     static constexpr double Straight_Cost = 0.0;

//     static constexpr double Edge_Walking_Cost = 1650.7;
// };

// score: 1230, time: 59780.4, speed: 200
// class Constant{
// public:

//     static constexpr double Left_Turn_Cost = 387;
//     static constexpr double Right_Turn_Cost = 394.0;
//     static constexpr double Back_Turn_Cost = 833.9;
//     static constexpr double Straight_Cost = 0.0;

//     static constexpr double Edge_Walking_Cost = 1747.0;
// };

// score: 1350, time: 62692.5, speed: 240
class Constant{
public:

    static constexpr double Left_Turn_Cost = 370.0;
    static constexpr double Right_Turn_Cost = 339.4;
    static constexpr double Back_Turn_Cost = 841.0;
    static constexpr double Straight_Cost = 0.0;

    static constexpr double Edge_Walking_Cost = 1500.1;
};

// score: 1260, time: 63042.7, speed: 240
// class Constant{
// public:

//     static constexpr double Left_Turn_Cost = 370.0;
//     static constexpr double Right_Turn_Cost = 339.4;
//     static constexpr double Back_Turn_Cost = 841.0;
//     static constexpr double Straight_Cost = 0.0;

//     static constexpr double Edge_Walking_Cost = 1500.7;
// };

enum class Facing{
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3,
    UNDEFINED
};

enum class Movement{
    MOVE_FORWARD,
    TURN_LEFT,
    TURN_RIGHT,
    TURN_BACK,
    UNDEFINED
};

struct Parameters{
    int start;
    int end;
    double weight;
    int direction;
};

std::string Upper(const std::string& s){
    std::string temp = s;
    for(char& c : temp){
        if(c >= 'a' && c <= 'z'){
            c = c - 'a' + 'A';
        }
    }
    return temp;
}

std::string RemoveSpace(const std::string& s) {
    std::string clean;
    for(const char& c : s) {
        if(c != ' ') clean += c;
    }
    return clean;
}

Facing IntToFacing(int _input){
    if(_input == 0) return Facing::NORTH;
    if(_input == 1) return Facing::EAST;
    if(_input == 2) return Facing::SOUTH;
    return Facing::WEST;
}

std::string FacingToString(const Facing& facing){
    if(facing == Facing::NORTH) return "north";
    if(facing == Facing::EAST) return "east";
    if(facing == Facing::SOUTH) return "south";
    return "west";
}

Facing StringToFacing(std::string s){
    s = Upper(s);
    s = RemoveSpace(s);
    if(s == "NORTH" || s == "N") return Facing::NORTH;
    if(s == "EAST" || s == "E") return Facing::EAST;
    if(s == "SOUTH" || s == "S") return Facing::SOUTH;
    if(s == "WEST" || s == "W") return Facing::WEST;
    return Facing::UNDEFINED;
}

