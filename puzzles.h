#pragma once

#include <string>
#include <vector>

struct Puzzle {
    std::string question;
    std::string answer;
};

extern std::vector<Puzzle> puzzles;
