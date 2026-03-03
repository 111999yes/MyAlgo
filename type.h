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
    WEST = 3
};