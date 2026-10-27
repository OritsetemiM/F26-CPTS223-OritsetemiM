#include "test.hpp"

//an advantage in using a linked list in this problem is how it dynamically
//allocates memory as needed so you dont have to worry about allocating a lot
//of memory when you don't know how much you need

//a disadvantage in using a linked list is you have to transverse the list to get to 
//a desired node. Arrays for example can use indexes to easily access desired elements.
//This isnt the case for linked lists



int main()
{
    Test test;
    Game game;
    int num = 0;
    do
    {
        num = game.gameMenu();
        switch (num)
        {
        case 1:
            //view rules
            cout << "The player will answer 20 multiple-choice questions about" 
            << "Linux commands. Each question is worth 1, 2, or 3 points depending"
            << "on its difficulty. Correct answers add points to the player's score," 
            << "while incorrect answers receive 0 points. The final score will be"
            << "recorded on the leaderboard." << endl;
            break;
        case 2:
            //play game
            
            game.runGame();
            break;
        case 3:
            //add commands
            game.addCommands();
            break;
        case 4:
            //remove commands
            game.removeCommands();
            break;
        case 5:
            //display commands
            game.displayCommands();
            break;
        case 6:
            //show leaderboard
            game.displayLeaderboard();
            break;
        case 7:
            //save and exit
            game.saveCommands();
            game.saveLeaderboard();
            break;

        case 8:
            //tests
            test.copiedListTest();
            cout << "copiedListTest Passed!" << endl;
            test.copyAssignmentTest();
            cout << "copyAssignmentTest Passed!" << endl;
            test.modificationTest();
            cout << "modificationTest Passed!" << endl;
            test.movedFromTest();
            cout << "movedFromTest Passed!" << endl;
            break;
        default:
            cout << "invalid response please input again" << endl;
            break;
        }
    } while (num != 7);
    
    return 0;
}