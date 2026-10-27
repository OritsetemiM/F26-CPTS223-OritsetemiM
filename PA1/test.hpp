#include <cassert>
#include "game.hpp"

class Test
{
    public:
        void copiedListTest()
        {
            //creates a list of commands
            List<Commands> list;
            Commands commands;

            //adds a command to the list
            commands.setDescription("TEST DESCRIPTION");
            commands.setCommand("TEST COMMAND");
            commands.setPoints(0);
            list.insertAtFront(commands);

            //copies the list to copy list
            List<Commands> copylist(list);

            //checks to make sure they are equal + deep copy check
            assert(copylist.getpHead()->getData().getCommand() == list.getpHead()->getData().getCommand());
            assert(copylist.getpHead()->getData().getDescription() == list.getpHead()->getData().getDescription());
            assert(copylist.getpHead()->getData().getPoints() == list.getpHead()->getData().getPoints());
            assert(copylist.getpHead() != list.getpHead());
        }
        void modificationTest()
        {
            //creates a list of commands
            List<Commands> list;
            Commands commands;

            //adds a command to the list
            commands.setDescription("TEST DESCRIPTION");
            commands.setCommand("TEST COMMAND");
            commands.setPoints(0);
            list.insertAtFront(commands);

            //copies the list to copy list
            List<Commands> copylist(list);
            //changes an attribute in copy list
            copylist.getpHead()->getData().setCommand("CHANGE TEST COMMAND");
            //changes an attribute in list
            list.getpHead()->getData().setPoints(3);
            //checks to see if the original command/copied points is still the same for the opposite command
            assert(list.getpHead()->getData().getCommand() == "TEST COMMAND");
            assert(copylist.getpHead()->getData().getPoints() == 0);
        }
        void copyAssignmentTest()
        {
            //creates two lists
            List<Commands> List1;
            List<Commands> List2;
            Commands commandsOne;
            Commands commandsTwo;

            //inserts a command into each of them
            commandsOne.setCommand("TEST COMMAND 1");
            commandsOne.setDescription("TEST DESCRIPTION 1");
            commandsOne.setPoints(1);
            commandsTwo.setCommand("TEST COMMAND 2");
            commandsTwo.setDescription("TEST DESCRIPTION 2");
            commandsTwo.setPoints(2);
            List1.insertAtFront(commandsOne);
            List2.insertAtFront(commandsTwo);

            //copy assignment test to make sure all the attributes are the same
            List2 = List1;
            assert(List2.getpHead()->getData().getCommand() == "TEST COMMAND 1");
            assert(List2.getpHead()->getData().getDescription() == "TEST DESCRIPTION 1");
            assert(List2.getpHead()->getData().getPoints() == 1);

            //copy assignment on list on itself to see all attributes are the same
            List1 = List1;
            assert(List1.getpHead()->getData().getCommand() == "TEST COMMAND 1");
            assert(List1.getpHead()->getData().getDescription() == "TEST DESCRIPTION 1");
            assert(List1.getpHead()->getData().getPoints() == 1);
        }
        void movedFromTest()
        {
            //creates a list of commands
            List<Commands> List1;
            Commands commandsOne;

            //inserts a command into the list
            commandsOne.setCommand("TEST COMMAND 1");
            commandsOne.setDescription("TEST DESCRIPTION 1");
            commandsOne.setPoints(1);
            List1.insertAtFront(commandsOne);

            //moves the contents of list1 into list2
            List<Commands> List2(std::move(List1));
            //check to see if list1 is empty
            assert(List1.getpHead() == nullptr);
            List1.insertAtFront(commandsOne);
            //check to see if the list can still be used
            assert(List1.getpHead() != nullptr);
            //check to see if all contents of list1 were moved to list2
            assert(List2.getpHead()->getData().getCommand() == "TEST COMMAND 1");
            assert(List2.getpHead()->getData().getDescription() == "TEST DESCRIPTION 1");
            assert(List2.getpHead()->getData().getPoints() == 1);
        }
    private:
};