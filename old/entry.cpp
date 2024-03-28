//
// Created by katar on 05.03.2024.
//

#include "entry.h"

entry::entry() {}

entry::~entry() {}

void readFile() {
    std::ifstream fin;
    std::string line;

    //open file
    fin.open("test.csv");
    while (!fin.eof()) {
        fin >> line;
        std::cout << line << " ";};
}