// src/ui.h
#pragma once

#include <string>
#include "logic.h"

void printKB(const std::string &msg);
void printDB(const std::string &msg);
void printGPT(const std::string &msg);

// Obtiene el ancho actual de la terminal (columnas)
int getTerminalWidth();

// Pinta el banner ASCII (solo al inicio)
void printHeader();

// Pinta el prompt y lee la línea de usuario,
// borrando el prompt para luego retornar el texto puro
std::string promptInput(const std::string &label = ">>");

// Imprime la línea del usuario alineada a la derecha
void printUser(const std::string &mensaje);

// Imprime la línea del bot (etiquetada)
void printBot(const std::string &mensaje);

// Imprime una línea de separación (opcional)
void printSeparator(char ch = '=');
