#include <iostream>
#include <fstream>
#include <set>
#include <cctype>
#include <filesystem>
#include <sstream>



std::string sanatize(const std::string& s) {
    auto start = s.find_first_not_of(" \t\r\n");
    auto end = s.find_last_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }

    return s.substr(start, end - start + 1);
}



std::set<std::string> get_content(std::string filename) {
    std::ifstream ReadFile(filename);
    std::string word;
    std::string line;

    std::set<std::string> words;

    while (getline(ReadFile, line)) {
        std::stringstream ss(line);

        while (ss >> word) {
            word = sanatize(word);
            if (!word.empty()) {
                words.insert(word);
            }
        }


    }

    ReadFile.close();

    return words;
}

bool exists(std::filesystem::path filename) {

    if (std::filesystem::exists(filename)) {
        return true;
    }
    return false;

}

int main(int argc, char* argv[]) {

    
    if (argc <= 1 || argc > 2) {
        std::cout << "./removedup [FILE].txt" << std::endl;
        return 1;
    }

    std::string filename = argv[1];

    if (!(exists(filename))) {
        std::cout << "This file does not exist!" << std::endl;
        return 1;
    }

    std::set<std::string> words = get_content(filename);
    for (std::string word : words) {
        std::cout << word << std::endl;
    }

    return 0;

}