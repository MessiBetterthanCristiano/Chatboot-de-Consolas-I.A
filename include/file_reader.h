// include/file_reader.h
#pragma once
#include <string>
#include <vector>
#include <optional>

// FileReader:
// - carga un archivo de preguntas/resp (`pregunta|respuesta`)
// - busca coincidencias exactas y por palabra clave
class FileReader {
public:
    // Carga el archivo en memoria. Devuelve false si falla al abrir.
    bool load(const std::string &path);
    
    // Busca una respuesta con coincidencia exacta (sin case-sensitive)
    std::optional<std::string> findExact(const std::string &query) const;
    
    // Busca la primera respuesta que contenga todas las palabras clave del query
    std::optional<std::string> findKeyword(const std::string &query) const;

private:
    // Par pregunta-respuesta
    std::vector<std::pair<std::string, std::string>> entries;
    
    // Utilidad: trim espacios y minusculizar
    static std::string toLowerTrim(const std::string &s);
};