#include <iostream>
#include <map>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
#include <string>




std::vector<std::map<std::string, std::string>> ReadContent(std::string filename) {
    std::ifstream ReadFile(filename);
    std::string word;
    std::string line;

    std::vector<std::map<std::string, std::string>> states;

    std::string abrev, name, govern, flower;




    while (getline(ReadFile, abrev)) {

        std::map<std::string, std::string> state;
        state["abrevation"] = abrev;

        if (!getline(ReadFile, name)) {
            break;
        }

        state["name"] = name;
        if (!getline(ReadFile, govern)) {
            break;
        }

        state["govern"] = govern;
        if (!getline(ReadFile, flower)) {
            break;
        }

        state["flower"] = flower;
        states.push_back(state);
    }
    ReadFile.close();

    return states;


}


void stateInfo(std::string state_abrevation, std::vector<std::map<std::string, std::string>> states) {

    for (const auto& state : states) {
        if (state.at("abrevation") == state_abrevation) {
            std::cout << "Abrevation: " << state.at("abrevation") << std::endl;
            std::cout << "Name: " << state.at("name") << std::endl;
            std::cout << "Governor: " << state.at("govern") << std::endl;
            std::cout << "Flower: " << state.at("flower") << std::endl;
            return;
        }

    }
    std::cout << "Could not find " << state_abrevation << std::endl;

}

void listStates(std::vector<std::map<std::string, std::string>> states) {
    for (const auto& state : states) {
        std::cout << state.at("abrevation") << std::endl;
    }
}


template <typename T>
void input(const std::string& question, T& value) {
    /*
    
    user input, has validation check
    
    */
    while (true) {
        std::cout << question << ": ";
        std::cin >> value; 

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Validation failed. Try again." << std::endl;
            
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        

    }
}

int main() {
    std::vector<std::map<std::string, std::string>> states = ReadContent("states.txt");
    std::string user;

    std::cout << "Hello user, to find a state input the abrevation of the state eg input AZ" << std::endl;
    std::cout << "input exit to quit the program" << std::endl;

    do {


        input("Command", user);

        if (user != "help" && user != "exit") {
            stateInfo(user, states);
        }

        if (user == "help") {
            listStates(states);
        }

    } while(user != "exit");


    return 0;
}