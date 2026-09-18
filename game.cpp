#include "game.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

int Game::gameMenu()
{

    string answer = "";
    cout << "Welcome to 20 Questions! Select the number of option you would like to choose." << endl;
    cout << "1. View Rules" << endl;
    cout << "2. Play A New Game" << endl;
    cout << "3. Add A Command" << endl;
    cout << "4. Remove A Command" << endl;
    cout << "5. Display All Commands" << endl;
    cout << "6. Show Leaderboard" << endl;
    cout << "7. Save and Exit" << endl;
    cout << "8. Tests" << endl;
    getline(cin,answer); //better the cin due to leftover \n when pressing enter
    cout << "ANSWER = [" << answer << "]" << endl;
    return stoi(answer);
}

void Game::runGame()
{
    string name = "", guess = "";
    int points = 0, questions = 0, numberOfAnswers = 0, used = 0, openSpot = 0;
    cout << "What is your name? " << endl;
    while(leaderboard[openSpot].getName() != " ") //goes to open spot in the leaderboad
    {
        openSpot++;
    }
    getline(cin, name);
    Node<Commands>* usedQuestions[20]; //array of used commands so there are no repeats
    while(questions < 20) //loops through 20 questions
    {
        cout << "Question "<< questions + 1 << endl; //shows the user how many questions they are on
        numberOfAnswers = 1;
        Node<Commands>* correctAnswer = commands.getpHead();
        int random = 0;
        bool duplicate = true;
        while(duplicate) //loop to check if duplicate
        {
            duplicate = false;

            //gets a random node from the list to be the answer
            random = rand() % commands.nodesInList();
            correctAnswer = commands.getpHead();
            for(int j = 0; j < random; j++)
            {
                correctAnswer = correctAnswer->getpNext();
            }
            //check if it is a duplicate
            for(int i = 0; i < used; i++)
            {
                if(correctAnswer == usedQuestions[i])
                {
                    duplicate = true;
                    break;
                }
            }
        }
        //adds answer to usedQuestions array
        usedQuestions[used] = correctAnswer;
        used++;
        //array for all answers in mc
        Node<Commands>* answers[4];
        answers[0] = correctAnswer;
        while(numberOfAnswers < 4) //loop to get all incorrect answers
        {
            random = rand() % commands.nodesInList();
            Node<Commands>* pCur = commands.getpHead();
            for(int j = 0; j < random; j++)
            {
                pCur = pCur->getpNext();
            }
            bool duplicate2 = false;
            //loop and check for no duplicate answers
            for(int k = 0; k < numberOfAnswers; k++)
            {
                if(answers[k] == pCur)
                {
                    duplicate2 = true;
                }
            }
            if(!duplicate2)
            {
                answers[numberOfAnswers] = pCur;
                numberOfAnswers++;
            }
        }

        //randomizes the order of all the answers
        int randomAnswer = rand() % 4;
        Node<Commands>* temp = answers[0];
        answers[0] = answers[randomAnswer];
        answers[randomAnswer] = temp;

        //asks the user the question
        cout << "Which describes the following command (1-4)? " << correctAnswer->getData().getCommand() <<endl;
        
        //all of the answers are displayed
        for(int i = 0; i < 4; i++)
        {
            cout << i + 1 << ". " << answers[i]->getData().getDescription() << endl;
        }

        getline(cin,guess); //user guess

        //if guess is correct add the points
        if(answers[stoi(guess)-1] == correctAnswer)
        {
            points += correctAnswer->getData().getPoints();
            cout << "Correct!" << endl;
        }
        else
        {
            cout << "Incorrect." << endl;
        }
        questions++;
    }
    //adds the player to the leaderboard and prints the final score
    leaderboard[openSpot].setName(name);
    leaderboard[openSpot].setPoints(points);
    cout << "Final Score: " << points << endl;
    
}
void Game::addCommands()
{
    Commands command(" "," ",0);
    int check = 0;
    while(check == 0)
    {
        string commandName = "";
        string description = "";
        string pointAmount = "";

        //asks the user for a command
        cout << "What is the name of the command? " << endl;
        getline(cin,commandName);
        cout << "What is the desription of this command? " << endl;
        getline(cin, description);
        cout << "How many points is this command worth? " << endl;
        getline(cin, pointAmount);
        command = Commands(commandName, description, stoi(pointAmount));

        //check if duplicate
        if(commands.contains(command))
        {
            cout << "You wrote a duplicate, would you like to still continue or change the text? (1 for change, 0 for no change) " << endl;
            string stringCheck = "";
            getline(cin, stringCheck);
            if(stoi(stringCheck) == 1)
            {
                continue;
            }
        }
        check = 1;
    }
    //insert at the front of the list if passed duplication test/user forces add
    commands.insertAtFront(command);
    cout << "Command added successfully!" << endl;
    check = 0;
}
void Game::loadCommands()
{
    //extracts the commands for commands.csv
    commands.extractCSVToList();
}
void Game::loadLeaderboard()
{
    //loads the leaderboard from leaderboard.csv
    std::ifstream infile("leaderboard.csv");
    string name = "", points = "";
    for(int i = 0; i < 100 && getline(infile, name, ','); i++)
    {
        getline(infile, points);

        leaderboard[i].setName(name);
        leaderboard[i].setPoints(stoi(points));
    }
}
void Game::removeCommands()
{
    string commandName = "";
    int position = 0;
    commands.printList();
    //doesnt remove commands if there are less the 20 words in list
    if(commands.nodesInList() <= 20)
    {
        cout << "There needs to be 20 commands in the database at all times. Please add more before deleting!" << endl;
        return;
    }
    //asks the user for which command to delete and if the command was found or not
    cout << "What command name out of this list would you like to remove? " << endl;
    getline(cin, commandName);
    Node<Commands>* pCur = commands.getpHead();
    while(pCur != nullptr)
    {
        if(pCur->getData().getCommand() == commandName)
        {
            commands.deleteNode(position);
            cout << "Command removed." << endl;
            return;
        }
        position++;
        pCur = pCur->getpNext();
    }
    cout << "The command you want deleted was not found. " << endl;

}
void Game::displayCommands()
{
    //prints list to screen
    commands.printList();
}
void Game::displayLeaderboard()
{
    //displays top three to screen from leaderboard array
    int i = 0;
    while(i < 3 && leaderboard[i].getName() != " ")
    {
        cout << i + 1 << ". " << leaderboard[i].getName() << "," << leaderboard[i].getPoints() << endl;
        i++;
    }
    if (i == 0)
    {
        cout << "No names in leaderboard currently! " << endl;
    }
}

void Game::saveCommands()
{
    //saves commands to csv file
    commands.printListToCSV();
}

void Game::saveLeaderboard()
{
    //save leaderboard to csv file in order of how many points
    std::ofstream outfile("leaderboard.csv");
    for(int i = 0; i < 100 - 1; i++)
    {
        for(int j = i + 1; j < 100; j++)
        {
            if(leaderboard[i].getPoints() < leaderboard[j].getPoints())
            {
                Leaderboard temp = leaderboard[i];
                leaderboard[i] = leaderboard[j];
                leaderboard[j] = temp;
            }
        }
    }
    for(int i = 0; leaderboard[i].getName() != " " && i < 100; i++)
    {
        outfile << leaderboard[i].getName() << "," << leaderboard[i].getPoints() << endl;
    }
    commands.~List();
}