#include "leaderboard.hpp"

//getter and setter definitions
string Leaderboard::getName()
{
    return this->name;
}

int Leaderboard::getPoints()
{
    return this->points;
}

void Leaderboard::setName(string name)
{
    this->name = name;
}

void Leaderboard::setPoints(int points)
{
    this->points = points;
}