// src/parser.cpp
#include "parser.h"

#include <algorithm>
#include <regex>
#include <sstream>
#include <vector>
#include <unordered_map>

// --- Helpers de normalización --- //

static std::string normalize(const std::string &s)
{
    // 1) trim
    size_t st = s.find_first_not_of(" \t\n\r");
    size_t en = s.find_last_not_of(" \t\n\r");
    std::string tmp = (st == std::string::npos) ? "" : s.substr(st, en - st + 1);

    // 2) quitar tildes (mismo método que FileReader)
    static const std::vector<std::pair<std::string, std::string>> accents = {
        {"á", "a"}, {"Á", "A"}, {"é", "e"}, {"É", "E"}, {"í", "i"}, {"Í", "I"}, {"ó", "o"}, {"Ó", "O"}, {"ú", "u"}, {"Ú", "U"}, {"ñ", "n"}, {"Ñ", "N"}, {"ü", "u"}, {"Ü", "U"}};
    for (auto &p : accents)
    {
        size_t pos = 0;
        while ((pos = tmp.find(p.first, pos)) != std::string::npos)
        {
            tmp.replace(pos, p.first.size(), p.second);
            pos += p.second.size();
        }
    }

    // 3) pasar a minúsculas
    std::transform(tmp.begin(), tmp.end(), tmp.begin(),
                   [](unsigned char c)
                   { return std::tolower(c); });

    // 4) eliminar puntuación (¿?¡!,:;.-)
    tmp = std::regex_replace(tmp, std::regex(R"([^\w\s])"), "");

    return tmp;
}

// --- parseInput --- //

Cmd parseInput(const std::string &rawInput)
{
    std::string text = normalize(rawInput);
    Cmd cmd;

    // 1) RECOMMEND_PLATFORM
    {
        std::regex re(R"(\b(juego|dame)\b.*\bpara\b\s*(ps5|ps4|xbox|switch|pc)\b)");
        std::smatch m;
        if (std::regex_search(text, m, re))
        {
            cmd.type = CmdType::RECOMMEND_PLATFORM;
            cmd.arg1 = m[2];
            return cmd;
        }
    }

    // 2) RECOMMEND_GENRE
    {
        std::regex re(R"(\b(rpg|shooter|indie|action|adventure)\b)");
        std::smatch m;
        if (std::regex_search(text, m, re))
        {
            cmd.type = CmdType::RECOMMEND_GENRE;
            cmd.arg1 = m[1];
            return cmd;
        }
    }

    // 3) RECOMMEND_MOOD
    {
        if (text.find("aburr") != std::string::npos)
        {
            cmd.type = CmdType::RECOMMEND_MOOD;
            cmd.arg1 = "relax";
            return cmd;
        }
        if (text.find("adrenalina") != std::string::npos ||
            text.find("emocion") != std::string::npos)
        {
            cmd.type = CmdType::RECOMMEND_MOOD;
            cmd.arg1 = "adrenaline";
            return cmd;
        }
    }

    // 4) TECH_SHEET
    {
        std::regex re(R"(\bsalio\b\s+(.+))");
        std::smatch m;
        if (std::regex_search(text, m, re))
        {
            cmd.type = CmdType::TECH_SHEET;
            cmd.arg1 = m[1];
            return cmd;
        }
    }

    // 5) TRIVIA
    {
        std::regex re(R"(\bdato\b.*\bloc[oa]\b.*\bde\b\s+(.+))");
        std::smatch m;
        if (std::regex_search(text, m, re))
        {
            cmd.type = CmdType::TRIVIA;
            cmd.arg1 = m[1];
            return cmd;
        }
    }

    // 6) COMPARE
    {
        // Capturamos de forma no-greedy todo entre 'mejor ' y ' o '
        std::regex re(R"(\bmejor\b\s+(.+?)\s+o\s+(.+))");
        std::smatch m;
        if (std::regex_search(text, m, re) && m.size() == 3)
        {
            cmd.type = CmdType::COMPARE;
            cmd.arg1 = m[1];
            cmd.arg2 = m[2];
            return cmd;
        }
    }

    // 7) UNKNOWN
    cmd.type = CmdType::UNKNOWN;
    return cmd;
}
