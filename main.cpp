#include <iostream>
#include <sstream>
#include "AVLh.h"

int main(){
    AVLTree t;

    // read first line of input from cin to get number of commands
    std::string line;
    getline(std::cin, line);
    // create an input stream from that line
    std::istringstream in(line);
    // read the first word from the input string
    std::string numCommand;
    in >> numCommand;

    // concatenate commands together
    std::string totalCommands;
    for (int i = 0; i < stoi(numCommand); i++) {
        std::string command;
        getline(std::cin, command);
        totalCommands = totalCommands + command + "\n";
    }

    // hold different commands in array to parse separately later and set array
    std::string commandArr[stoi(numCommand)];
    for (int i = 0; i < stoi(numCommand); i++) {
        // inspired by https://cplusplus.com/reference/string/string/substr/
        std::size_t pos = totalCommands.find("\n");
        commandArr[i] = totalCommands.substr(0, pos);
        totalCommands = totalCommands.substr(pos + 1);
    }

    // parse commands
    for (int i = 0; i < stoi(numCommand); i++) {
        std::string firstWord;
        std::size_t pos = commandArr[i].find(" ");
        firstWord = commandArr[i].substr(0, pos);
        if (pos == std::string::npos) {
            if (commandArr[i] == "printInorder") {
                t.printInOrder();
            }
            else if (commandArr[i] == "printPostorder") {
                t.printPostOrder();
            }
            else if (commandArr[i] == "printPreorder") {
                t.printPreOrder();
            }
            else if (commandArr[i] == "printLevelCount") {
                t.printLevelCount();
            }
            else {
                std::cout<<"unsuccessful"<<"\n";
            }
        }
        else {
            if (firstWord == "insert") {
                std::string secondWord;
                std::string thirdWord;
                bool success = false;
                // this string of nested if statements is meant to find ONLY when the insert command is the appropriate format/style
                // it breaks up the command into three different words to test
                if (commandArr[i].length() > pos + 2) {
                    commandArr[i] = commandArr[i].substr(pos + 1);
                    if (commandArr[i][0] == '"') {
                        commandArr[i] = commandArr[i].substr(1);
                        pos = commandArr[i].find('"');
                        if (pos != std::string::npos) {
                            secondWord = commandArr[i].substr(0, pos);
                            if (secondWord.length() > 0) {
                                if (commandArr[i].length() > pos + 2) {
                                    commandArr[i] = commandArr[i].substr(pos + 2);
                                    pos = commandArr[i].find('\n');
                                    thirdWord = commandArr[i].substr(0, pos);
                                    if (thirdWord.length() == 8) {
                                        success = true;
                                    }
                                }
                            }
                        }
                    }
                }
                bool secondSuccess = true;
                bool thirdSuccess = true;
                if (success) {
                    // check if the name is all letters or space
                    secondSuccess = AVLTree::checkName(secondWord);
                    // check if the id is all digits
                    thirdSuccess = AVLTree::checkID(thirdWord);
                }
                if (success && secondSuccess && thirdSuccess) {
                    t.insert(secondWord, thirdWord);
                }
                else {
                    std::cout<<"unsuccessful\n";
                }
            }
            else if (firstWord == "remove") {
                // get the second word in the command
                std::string secondWord;
                bool success = false;
                if (commandArr[i].length() > pos + 2) {
                    secondWord = commandArr[i].substr(pos + 1);
                    success = true;
                }
                if (success) {
                    t.remove(secondWord);
                }
                else {
                    std::cout<<"unsuccessful\n";
                }
            }
            else if (firstWord == "removeInorder") {
                // get the second word of the command
                std::string secondWord;
                bool success = false;
                if (commandArr[i].length() > pos + 1) {
                    secondWord = commandArr[i].substr(pos + 1);
                    success = true;
                }
                // check if it is a digit
                bool secondSuccess = true;
                if (success) {
                    secondSuccess = AVLTree::checkID(secondWord);
                }
                if (success && secondSuccess) {
                    t.removeInOrder(stoi(secondWord));
                }
                else {
                    std::cout<<"unsuccessful\n";
                }
            }
            else if (firstWord == "search") {
                // get the second word of the command
                std::string secondWord;
                bool success = false;
                if (commandArr[i].length() > pos + 2) {
                    secondWord = commandArr[i].substr(pos + 1);
                    success = true;
                }
                bool secondSuccess = true;
                bool searchType = true;
                if (success) {
                    // test if the second word has quotations to see if it is searchName or searchID
                    if (secondWord[0] == '"' && secondWord[secondWord.length() - 1] == '"') {
                        secondWord = secondWord.substr(1, secondWord.length() - 2);
                        secondSuccess = AVLTree::checkName(secondWord);
                    }
                        // no quotations means it is searchID, so it should be all digits and 8 characters long
                    else if (secondWord.length() == 8) {
                        searchType = false;
                        secondSuccess = AVLTree::checkID(secondWord);
                    }
                        // neither cases fulfilled means this is unusccessful
                    else {
                        secondSuccess = false;
                    }
                }
                if (success & secondSuccess) {
                    if (searchType) {
                        t.searchName(secondWord);
                    }
                    else {
                        t.searchID(secondWord);
                    }
                } else {
                    std::cout<<"unsuccessful"<<"\n";
                }
            }
            else {
                std::cout<<"unsuccessful"<<"\n";
            }
        }
    }

    return 0;
}