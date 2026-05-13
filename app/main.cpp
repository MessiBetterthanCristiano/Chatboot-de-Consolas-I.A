// src/main.cpp
#include "parser.h"
#include "logic.h"
#include "ui.h"

#include <iostream>

using namespace std;

#define RESET "\033[0m"

#define BOLD_GREEN "\033[1;92m"
#define BOLD_CYAN "\033[1;96m"

int main()
{
    initLogic();

    // 1) cabecera fija
    printHeader();
    printSeparator('=');

    cout << BOLD_CYAN << "NPC-Gpt: " << RESET << "🎮 Bienvenido a " << BOLD_GREEN << "NPC-GPT, " << RESET << "El Guardian del Reino Pixelado 🎮.\n\n"
         << "¡Saludos, viajero de la consola! Prepárate para:\n"
         << "    • 📖 Explorar nuestro archivo de sabiduría(“conocimiento.txt”)\n"
         << "    • 🗄️ Navegar por catálogos y estadísticas en la base de datos\n"
         << "    • 🤖 Consultar a nuestra mente maestra en la nube : ChatGPT\n\n"
         << "Teclea tu primera pregunta y comencemos esta aventura interactiva.\n"
         << endl;

    // 2) bucle
    while (true)
    {
        auto input = promptInput(">>"); // muestra prompt y lee
        if ((input == "salir") || (input == "adios"))
        { // salida limpia
            printUser(input);
            cout << BOLD_CYAN << "NPC-Gpt: " << RESET << "🚀 ¡Misión Completada… Por Ahora! 🚀\n\n"
                 << "Que tus controles nunca se agoten y tus aventuras sigan brillando.\n"
                 << "¡Hasta la próxima, héroe del Reino Pixelado! 🎮 \n\n";
            break;
        }
        printUser(input); // eco del usuario

        auto [src, reply] = handleCommand(parseInput(input), input);

        // 3) según la fuente, imprime con su color
        switch (src)
        {
        case Source::KB:
            printKB(reply);
            break;
        case Source::DB:
            printDB(reply);
            break;
        case Source::GPT:
            printGPT(reply);
            break;
        }
    }

    printSeparator('-');

    return 0;
}
