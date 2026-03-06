#pragma once

const int INF = 1e9;

class Constant{
public:

    static constexpr double Left_Turn_Cost = 10.0;
    static constexpr double Right_Turn_Cost = 10.0;
    static constexpr double Back_Turn_Cost = 21.0;
    static constexpr double Straight_Cost = 0.0;

    static constexpr double Edge_Walking_Cost = 0.0;
};

enum class Facing{
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3,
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

Facing StringToFacing(const std::string& s){
    std::string temp = RemoveSpace(Upper(s));   //or parser cannot deal with spaces
    if(temp == "NORTH" || temp == "N") return Facing::NORTH;
    if(temp == "EAST" || temp == "E") return Facing::EAST;
    if(temp == "SOUTH" || temp == "S") return Facing::SOUTH;
    if(temp == "WEST" || temp == "W") return Facing::WEST;
    return Facing::UNDEFINED;
}

