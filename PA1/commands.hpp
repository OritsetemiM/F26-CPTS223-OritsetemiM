#include <string>
#include <iostream>

using namespace std;


class Commands
{
    public:
    //commands constructors
    Commands()
    {
        commandName = "";
        description = "";
        points = 0;
    }
    Commands(string command, string description, int points)
    {
        this->commandName = command;
        this->description = description;
        this->points = points;
    }

    //initalizing getters and setters
    string getCommand();
    string getDescription();
    int getPoints();
    void setCommand(string commandName);
    void setDescription(string description);
    void setPoints(int points);

    //overloading operators to extract and print to csv files
    friend std::ostream& operator<<(std::ostream& out, Commands& command);
    friend std::istream& operator>>(std::istream& in, Commands& command);
    bool operator==(Commands& other);



    

    private:
    string commandName;
    string description;
    int points;
};