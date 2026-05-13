// include/chatgpt.h
#pragma once

#include <string>

/// askChatGPT
///   - Envía `prompt` a la API de OpenAI (chat/completions)
///   - Devuelve el texto de la primera respuesta
///   - Lanza std::runtime_error si hay fallo de red o parseo
std::string askChatGPT(const std::string &prompt);
