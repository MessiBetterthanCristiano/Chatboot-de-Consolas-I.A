// include/parser.h
#pragma once
#include <string>

enum class CmdType {
    RECOMMEND_PLATFORM,
    RECOMMEND_GENRE,
    RECOMMEND_MOOD,
    TECH_SHEET,
    TRIVIA,
    COMPARE,
    UNKNOWN
};

struct Cmd {
    CmdType type   = CmdType::UNKNOWN;
    std::string arg1;
    std::string arg2;
};

Cmd parseInput(const std::string &rawInput);
