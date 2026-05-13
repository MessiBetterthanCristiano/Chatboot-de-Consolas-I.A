// src/file_reader.cpp
#include "file_reader.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

bool FileReader::load(const std::string &path)
{
    entries.clear();
    std::ifstream in(path);
    if (!in.is_open())
        return false;
    std::string line;
    while (std::getline(in, line))
    {
        std::stringstream ss(line);
        std::string question, answer;
        if (!std::getline(ss, question, '|'))
            continue;
        if (!std::getline(ss, answer))
            continue;
        entries.emplace_back(toLowerTrim(question), answer);
    }
    return true;
}

std::optional<std::string> FileReader::findExact(const std::string &query) const
{
    std::string q = toLowerTrim(query);
    for (auto &p : entries)
    {
        if (p.first == q)
            return p.second;
    }
    return std::nullopt;
}

std::optional<std::string> FileReader::findKeyword(const std::string &query) const
{
    std::string q = toLowerTrim(query);
    // Split q en palabras
    std::istringstream iss(q);
    std::vector<std::string> words;
    std::string w;
    while (iss >> w)
        words.push_back(w);
    for (auto &p : entries)
    {
        bool all = true;
        std::string key = p.first;
        for (auto &word : words)
        {
            if (key.find(word) == std::string::npos)
            {
                all = false;
                break;
            }
        }
        if (all)
            return p.second;
    }
    return std::nullopt;
}

std::string FileReader::toLowerTrim(const std::string &s)
{
    // Paso 1: quitar espacios al inicio/final
    size_t start = s.find_first_not_of(" \t\n\r");
    if (start == std::string::npos)
        return "";
    size_t end = s.find_last_not_of(" \t\n\r");
    std::string tmp = s.substr(start, end - start + 1);

    // Paso 2: reemplazar acentos (UTF-8) por su equivalente ASCII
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

    // Paso 3: pasar todo a minúsculas
    std::transform(tmp.begin(), tmp.end(), tmp.begin(),
                   [](unsigned char c)
                   { return std::tolower(c); });

    return tmp;
}