// src/chatgpt.cpp
#include "chatgpt.h"
#include <curl/curl.h>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include "json.hpp" // <<<<< include de nlohmann/json.hpp

using json = nlohmann::json;

// Callback para acumular la respuesta HTTP
static size_t writeCallback(char *ptr, size_t size, size_t nmemb, void *userdata)
{
    auto &resp = *static_cast<std::string *>(userdata);
    resp.append(ptr, size * nmemb);
    return size * nmemb;
}

std::string askChatGPT(const std::string &prompt)
{
    // 1) Leer clave de entorno
    const char *api_key = std::getenv("OPENAI_API_KEY");
    if (!api_key)
    {
        throw std::runtime_error("OPENAI_API_KEY no definida");
    }

    // 2) Montar JSON del body
    json body = {
        {"model", "gpt-3.5-turbo"},
        {"messages", json::array({{{"role", "system"},
                                   {"content",
                                    "Eres un **experto EN VIDEOJUEGOS de todas las plataformas** (desde Atari hasta PS5). "
                                    "Responde SIEMPRE de forma directa y breve, sin pedir aclaraciones. "
                                    "Si la pregunta es sobre videojuegos, contesta con datos concretos (recomendaciones, fechas, curiosidades, etc.)."
                                    "Si la pregunta no tiene nada que ver con videojueos, indica que no es tu especialidad y despues responde de manera breve"}},
                                  {{"role", "user"}, {"content", prompt}}})},
        {"max_tokens", 150},
        {"temperature", 0.3}};
    std::string body_str = body.dump();

    // 3) Configurar CURL
    CURL *curl = curl_easy_init();
    if (!curl)
        throw std::runtime_error("No se pudo inicializar libcurl");

    std::string response;
    struct curl_slist *headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    std::string auth = std::string("Authorization: Bearer ") + api_key;
    headers = curl_slist_append(headers, auth.c_str());

    curl_easy_setopt(curl, CURLOPT_URL, "https://api.openai.com/v1/chat/completions");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body_str.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // 4) Ejecutar petición
    CURLcode res = curl_easy_perform(curl);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    if (res != CURLE_OK)
    {
        throw std::runtime_error(
            std::string("curl_easy_perform() falló: ") + curl_easy_strerror(res));
    }

    // 5) Parsear JSON de OpenAI
    auto j = json::parse(response);
    try
    {
        return j.at("choices")
            .at(0)
            .at("message")
            .at("content")
            .get<std::string>();
    }
    catch (json::exception &e)
    {
        throw std::runtime_error(std::string("Error parseando JSON: ") + e.what());
    }
}
