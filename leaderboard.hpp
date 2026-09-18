#include <string>

using namespace std;

class Leaderboard
{
    public:
    //leaderboard constructor
        Leaderboard()
        {
            this->name = " ";
            this->points = 0;
        }
        //getters and setters
        string getName();
        int getPoints();
        void setName(string name);
        void setPoints(int points);
    private:
        string name;
        int points;

};