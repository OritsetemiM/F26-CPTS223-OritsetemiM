#include "list.hpp"
#include "commands.hpp"
#include "leaderboard.hpp"
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

class Game{
public:
    //game constructor, loads the commands into the list and the leaderboard into the array
    Game()
    {
        loadCommands();
        loadLeaderboard();
    }
    //prints menu
    int gameMenu();

    //runs game
    void runGame();

    //adds commands to the list
    void addCommands();

    //loads commands into the list
    void loadCommands();

    //loads leaderboard into the list
    void loadLeaderboard();

    //removes commands from the list
    void removeCommands();

    //displays the commands to the screen
    void displayCommands();

    //displays the top 3 in the leaderboard
    void displayLeaderboard();

    //saves the commands to commands.csv
    void saveCommands();

    //saves the leaderboard to leaderboard.csv
    void saveLeaderboard();

private:
    List<Commands> commands;
    Leaderboard leaderboard[100];
};
