#pragma once
#include <string>
#include "parser.h"

/// Inicializa cualquier estado de la lógica (por ejemplo, carga conocimiento.txt)
void initLogic();

enum class Source {KB, DB, GPT };

/// Ejecuta un comando parseado:
///  - Primero busca en el FileReader.
///  - Luego consulta la BD para recomendaciones, fechas, trivia, comparaciones.
///  - Si nada aplica, retorna un mensaje por defecto (o puede delegar a ChatGPT).
// std::string handleCommand(const Cmd &cmd, const std::string &rawInput);

std::pair<Source, std::string> handleCommand(const Cmd &cmd, const std::string &rawInput);
