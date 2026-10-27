#include "commands.hpp"


//getters and setter declerations
string Commands::getCommand()
{
    return this->commandName;
}
string Commands::getDescription()
{
    return this->description;
}
int Commands::getPoints()
{
    return this->points;
}
void Commands::setCommand(string commandName)
{
    this->commandName = commandName;
}
void Commands::setDescription(string description)
{
    this->description = description;
}
void Commands::setPoints(int points)
{
    this->points = points;
}


//overloading operators
std::ostream& operator<<(std::ostream& out, Commands& command)
{
    out << command.commandName << "," << command.description << "," << command.points;
    return out;
}
std::istream& operator>>(std::istream& in, Commands& command)
{
    getline(in, command.commandName, ',');
    getline(in, command.description, ',');
    in >> command.points;
    in.ignore(); //removes new line

    return in;
}

bool Commands::operator==(Commands& other)
{
    return this->commandName == other.commandName || this->description == other.description;
}
