// src/ui.cpp
#include "ui.h"
#include <iostream>
#include <algorithm>
#include <sys/ioctl.h>
#include <unistd.h> // STDOUT_FILENO
#include <sstream>
#include <vector>

#define RESET "\033[0m"

// Colores en negrita
#define BOLD_BLUE "\033[1;94m"    // conocimiento.txt
#define BOLD_YELLOW "\033[1;93m"  // base de datos
#define BOLD_MAGENTA "\033[1;95m" // ChatGPT
#define BOLD_CYAN "\033[1;96m"
#define BOLD_GREEN "\033[1;92m"
#define BOLD_ORANGE "\033[1;38;5;208m"
#define BOLD_PURPLE "\033[1;38;5;129m"
#define BOLD_PINK "\033[1;38;5;205m"
#define BOLD_BWHITE "\033[1;97m"

#define BWHITE "\033[97m"
#define PINK "\033[38;5;205m"
#define PURPLE "\033[38;5;129m"
#define ORANGE "\033[38;5;208m"

using namespace std;

void printKB(const std::string &msg)
{
    std::cout << BOLD_BLUE << "Npc-Gpt (conocimiento) 📖 : " << RESET << msg << "\n\n";
}

// respuesta de la base de datos en magenta:
void printDB(const std::string &msg)
{
    cout << BOLD_ORANGE << "WARNING: " << RESET << ORANGE << "No tengo nada en mi archivo de conocimientos local, voy a revisar la base de datos" << RESET << endl;
    std::cout << BOLD_MAGENTA << "Npc-Gpt (Base de Datos) 🗄️ : " << RESET << msg << "\n\n";
}

// respuesta de ChatGPT en amarillo:
void printGPT(const std::string &msg)
{
    cout << BOLD_ORANGE << "WARNING: " << RESET << ORANGE << "No encontre nada en mi archivo de conocimientos local ni en mi base de datos, le preguntare a mi amigo ChatGPT" << RESET << endl;
    std::cout << BOLD_YELLOW << "Npc-Gpt (Chat-Gpt) 🤖 : " << RESET << msg << "\n\n";
}

// static const int TERMINAL_WIDTH = 80;

// Antes teníamos un ancho fijo; lo convertimos a función:
int getTerminalWidth()
{
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0)
    {
        return w.ws_col;
    }
    return 120; // fallback razonable
}

// src/ui.cpp (continúa después de getTerminalWidth)

static std::vector<std::string> wrapText(const std::string &text, int maxWidth)
{
    std::istringstream words(text);
    std::string word, line;
    std::vector<std::string> lines;
    while (words >> word)
    {
        if (line.empty())
        {
            line = word;
        }
        else if ((int)line.size() + 1 + (int)word.size() <= maxWidth)
        {
            line += ' ' + word;
        }
        else
        {
            lines.push_back(line);
            line = word;
        }
    }
    if (!line.empty())
        lines.push_back(line);
    return lines;
}

// void printHeader() {
//     std::cout << GREEN
//               << R"(
//      _   _   _____     _____             _____   _____    _______
//     | \ | | |  __ \   / ____|           / ____| |  __ \  |__   __|
//     |  \| | | |__) | | |       ______  | |  __  | |__) |    | |
//     | . ` | |  ___/  | |      |______| | | |_ | |  ___/     | |
//     | |\  | | |      | |____           | |__| | | |         | |
//     |_| \_| |_|       \_____|           \_____| |_|         |_|
//     )"
//               << RESET << "\n\n";
// }

void printHeader()
{
    // Array con cada línea de tu ASCII art
    static const std::vector<std::string> title = {
        R"( _   _   _____     _____             _____   _____    _______ )",
        R"(| \ | | |  __ \   / ____|           / ____| |  __ \  |__   __|)",
        R"(|  \| | | |__) | | |       ______  | |  __  | |__) |    | |   )",
        R"(| . ` | |  ___/  | |      |______| | | |_ | |  ___/     | |   )",
        R"(| |\  | | |      | |____           | |__| | | |         | |   )",
        R"(|_| \_| |_|       \_____|           \_____| |_|         |_|   )"};

    int width = getTerminalWidth();
    for (auto &line : title)
    {
        // std::cout<<line.size();
        int pad = std::max(0, (width - static_cast<int>(line.size())) / 2);
        std::cout << std::string(pad, ' ') << BOLD_GREEN << line << RESET << "\n";
    }
    std::cout << "\n";
}

std::string promptInput(const std::string &label)
{
    // muestra prompt
    std::cout << BOLD_YELLOW << label << " " << RESET << std::flush;
    std::string line;
    if (!std::getline(std::cin, line))
        return "";
    // borra la línea entera
    std::cout << "\033[A\033[K";
    return line;
}

void printUser(const std::string &mensaje)
{
    int termW = getTerminalWidth();
    int espacios = std::max(0, termW - int(mensaje.length()) - 5);
    std::cout << std::string(espacios, ' ')
              << BOLD_GREEN << "Tú: " << RESET << mensaje << "\n\n";
}

void printBot(const std::string &mensaje)
{
    int termW = getTerminalWidth();
    const std::string etiqueta = "NPC-Gpt: ";
    int contentWidth = termW - etiqueta.size();
    auto lines = wrapText(mensaje, contentWidth);

    // Primera línea con la etiqueta
    if (!lines.empty())
    {
        std::cout << BOLD_CYAN << etiqueta << RESET << BOLD_BWHITE << lines[0] << RESET << "\n";
        // Resto de líneas, alineadas al contenido
        for (size_t i = 1; i < lines.size(); ++i)
        {
            std::cout << std::string(etiqueta.size(), ' ')
                      << lines[i] << "\n";
        }
    }
    std::cout << "\n";
}

void printSeparator(char ch)
{
    int w = getTerminalWidth();
    std::cout << BOLD_YELLOW << std::string(w, ch) << RESET << "\n\n";
}
