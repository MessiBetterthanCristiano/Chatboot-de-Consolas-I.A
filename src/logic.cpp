#include "logic.h"
#include "file_reader.h"
#include "db.h"
#include "chatgpt.h"

#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <sstream>
#include <random>
#include <iostream>
#include <memory>

using namespace std;

// Variables estáticas de módulo
static FileReader fr;
static std::mt19937 rng{std::random_device{}()};

void initLogic()
{
    // Cargar nuestro "conocimiento" de preguntas fijas
    if (!fr.load("data/conocimiento.txt"))
    {
        // si falla, podrías lanzar o simplemente seguir
    }
}

std::pair<Source, std::string> handleCommand(const Cmd &cmd, const std::string &rawInput)
{
    // 1) Intento en conocimiento.txt
    if (auto ex = fr.findExact(rawInput))
    {
        return {Source::KB, *ex};
    }
    if (auto kw = fr.findKeyword(rawInput))
    {
        return {Source::KB, *kw};
    }

    // 2) Conexión a BD
    std::unique_ptr<sql::Connection> conn{getConnection()};

    switch (cmd.type)
    {
    case CmdType::RECOMMEND_PLATFORM:
    {

        std::string plat = cmd.arg1;

        if (plat == "ps4" || plat == "ps5")
        {
            plat = "playstation";
        }

        else if (plat == "xbox")
        {
            plat = "xbox x/s";
        }
        // switch → "nintendo switch"
        else if (plat == "switch")
        {
            plat = "nintendo switch";
        }
        // Elige un juego aleatorio de esa plataforma
        auto ps = conn->prepareStatement(
            "SELECT G.title "
            "FROM Games G JOIN Platforms P ON G.platform_id=P.id "
            "WHERE LOWER(P.name)=LOWER(?) "
            "ORDER BY RAND() LIMIT 1");
        ps->setString(1, plat);
        // ps->setString(1, cmd.arg1);
        std::unique_ptr<sql::ResultSet> rs{ps->executeQuery()};
        if (rs->next())
            return {Source::DB, rs->getString("title")};
        break;
    }

    case CmdType::RECOMMEND_GENRE:
    {
        auto ps = conn->prepareStatement(
            "SELECT title FROM Games G "
            "JOIN Genres Z ON G.genre_id=Z.id "
            "WHERE LOWER(Z.name)=LOWER(?) "
            "ORDER BY RAND() LIMIT 1");
        ps->setString(1, cmd.arg1);
        std::unique_ptr<sql::ResultSet> rs{ps->executeQuery()};
        if (rs->next())
            return {Source::DB, rs->getString("title")};
        break;
    }

    case CmdType::RECOMMEND_MOOD:
    {
        auto ps = conn->prepareStatement(
            "SELECT title FROM Games G "
            "JOIN Moods M ON G.mood_id=M.id "
            "WHERE LOWER(M.name)=LOWER(?) "
            "ORDER BY RAND() LIMIT 1");
        ps->setString(1, cmd.arg1);
        std::unique_ptr<sql::ResultSet> rs{ps->executeQuery()};
        if (rs->next())
            return {Source::DB, rs->getString("title")};
        break;
    }

    case CmdType::TECH_SHEET:
    {
        auto ps = conn->prepareStatement(
            "SELECT release_date FROM Games WHERE LOWER(title)=LOWER(?)");
        ps->setString(1, cmd.arg1);
        std::unique_ptr<sql::ResultSet> rs{ps->executeQuery()};
        if (rs->next())
            return {Source::DB, std::string("Fecha de lanzamiento: ") + rs->getString("release_date")};
        break;
    }

    case CmdType::TRIVIA:
    {
        auto ps = conn->prepareStatement(
            "SELECT text FROM Trivia T "
            "JOIN Games G ON T.game_id=G.id "
            "WHERE LOWER(G.title)=LOWER(?) ORDER BY RAND() LIMIT 1");
        ps->setString(1, cmd.arg1);
        std::unique_ptr<sql::ResultSet> rs{ps->executeQuery()};
        if (rs->next())
            return {Source::DB, rs->getString("text")};
        break;
    }

    case CmdType::COMPARE:
    {
        // Obtener score medio de arg1 y arg2
        auto getScore = [&](const std::string &title)
        {
            auto ps = conn->prepareStatement(
                "SELECT AVG(value) AS avg_score FROM Scores S "
                "JOIN Games G ON S.game_id=G.id "
                "WHERE LOWER(G.title)=LOWER(?)");
            ps->setString(1, title);
            std::unique_ptr<sql::ResultSet> rs{ps->executeQuery()};
            return rs->next() ? rs->getDouble("avg_score") : 0.0;
        };
        double s1 = getScore(cmd.arg1);
        double s2 = getScore(cmd.arg2);
        std::ostringstream ss;
        ss.setf(std::ios::fixed);
        ss.precision(2);
        ss << cmd.arg1 << " (" << s1 << ") vs "
           << cmd.arg2 << " (" << s2 << "). ";
        ss << (s1 >= s2 ? cmd.arg1 : cmd.arg2) << " es mejor.";
        return {Source::DB, ss.str()};
    }

    default:
        break;
    }

    // 3) Fallback si BD no encontró nada
    // return "No encontré nada en mi BD… pero se lo pregunto a mi colega ChatGPT.";
    auto gptReply = askChatGPT(rawInput);
    return {Source::GPT, gptReply};
}
