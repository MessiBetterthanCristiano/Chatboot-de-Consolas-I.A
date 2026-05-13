# 🎮 Chat-bot de Recomendaciones de Videojuegos 🎮

[![Build Status](https://img.shields.io/badge/build-passing-brightgreen.svg)](https://github.com/FredyGus/Chat-Bot/actions)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?style=flat-square)
![License: MIT](https://img.shields.io/badge/License-MIT-yellow?style=flat-square)
![Docker](https://img.shields.io/badge/Docker-ready-blue?logo=docker&style=flat-square)
![MySQL](https://img.shields.io/badge/Database-MySQL-4479A1?logo=mysql&style=flat-square)
![Flyway](https://img.shields.io/badge/Migrations-Flyway-ec912f?logo=flyway&style=flat-square)
![nlohmann/json](https://img.shields.io/badge/JSON-nlohmann--json-000?style=flat-square)
![cppconn](https://img.shields.io/badge/Connector-cppconn-0082D5?style=flat-square)
![libcurl](https://img.shields.io/badge/HTTP-libcurl-34436A?style=flat-square)
![OpenAI](https://img.shields.io/badge/API-OpenAI-black?logo=openai&style=flat-square)
![Status: Ready](https://img.shields.io/badge/Status-Ready-green?style=flat-square)
[![🔖 Version](https://img.shields.io/badge/Version-1.0.0-blue?style=flat-square)]()
![Platform Linux](https://img.shields.io/badge/Platform-Linux-yellow?logo=linux&style=flat-square)
![Platform Windows](https://img.shields.io/badge/Platform-Windows-blue?logo=windows&style=flat-square)
![Platform macOS](https://img.shields.io/badge/Platform-macOS-grey?logo=apple&style=flat-square)
[![🔄 Dependencies](https://img.shields.io/badge/dependencies-up%20to%20date-brightgreen?style=flat-square)]()
[![Maintenance](https://img.shields.io/maintenance/yes/2025?style=flat-square)]()

## 📚 Tabla de Contenidos

- [📖 Descripción](#descripción)  
  - [🎯 Funcionalidades principales](#funcionalidades-principales)  
  - [❓ ¿Por qué usar este bot?](#por-qué-usar-este-bot)  
- [🚀 Tecnologías Utilizadas](#tecnologías-utilizadas)
- [📁 Estructura del Proyecto](#estructura-del-proyecto)
- [🗄️ Estructura de la Base de Datos](#estructura-de-la-base-de-datos)


## 📖 Descripción

¡Bienvenido al **Chat-bot de Recomendaciones de Videojuegos**! 🤖🎮  
Un asistente conversacional de consola, construido completamente en **C++17**, que te ayuda a encontrar tu próximo título favorito de forma rápida, fácil y entretenida.

Este proyecto sigue una arquitectura **modular** y **escalable**:  
1. **Lógica de recomendaciones** – basada en tu plataforma y género preferido, con respuestas predefinidas y fallback inteligente.  
2. **Persistencia en MySQL** – toda la información de juegos, puntuaciones y usuarios queda almacenada en una base de datos robusta, versionada con **Flyway** para migraciones seguras.  
3. **Comunicación con APIs externas** – integración con la **API de OpenAI** para enriquecer la conversación con lenguaje natural, y **libcurl** para realizar peticiones HTTP de forma asíncrona.  
4. **Serialización JSON** – uso de **nlohmann/json** para leer/escribir configuraciones y resultados de forma sencilla y legible.  
5. **Conector cppconn** – driver oficial de MySQL para C++, garantizando alto rendimiento y fiabilidad en cada consulta.

### 🎯 Funcionalidades principales
- 🗣️ **Chat en tiempo real**: inicia una sesión interactiva y realiza preguntas tan simples como “¿Qué juego de acción me recomiendas?”  
- 📊 **Estadísticas y métricas**: consulta rankings de popularidad, compara puntuaciones de Metacritic y genera informes rápidos directamente desde la consola.  
- 🛠️ **Configuración flexible**: adapta puertos, credenciales y parámetros del bot mediante archivos `.env` y JSON, sin recompilar el proyecto.  
- 🚢 **Despliegue sencillo**: empaqueta todo en contenedores Docker para que funcione igual en Linux, Windows o macOS.

### 🚀 ¿Por qué usar este bot?
- **Rendimiento** nativo de C++ con gestión manual de memoria y optimizaciones de último nivel.  
- **Portabilidad** total gracias a Docker: olvídate de conflictos de dependencias.  
- **Escalabilidad**: añade nuevas reglas de recomendación, fuentes de datos o servicios externos en minutos.  
- **Experiencia de usuario** mejorada con mensajes de bienvenida, despedida y colores ANSI personalizados para diferenciar bloques de texto.

Empieza a descubrir tu próxima aventura de gaming con un solo comando en tu terminal. ¡Deja que el bot haga el trabajo duro y dedícate a jugar! 🌟🕹️  

## 🚀 Tecnologías Utilizadas

| Tecnología                      | Descripción                                                |
|---------------------------------|------------------------------------------------------------|
| Docker + Docker Compose         | Entornos reproducibles y orquestación de contenedores      |
| C++17                           | Lógica central del bot                                     |
| MySQL                           | Base de datos relacional                                   |
| Flyway                          | Versionado y migración de esquemas en la base de datos     |
| nlohmann/json                   | Serialización y deserialización JSON                       |
| MySQL Connector/C++ (cppconn)   | Comunicación eficiente entre C++ y MySQL                   |
| libcurl                         | Peticiones HTTP y consumo de APIs                          |
| OpenAI API                      | Integración con OpenAI para respuestas en lenguaje natural |
| Git/GitHub                      | Control de versiones y colaboración                        |

## 📁 Estructura del Proyecto

```plaintext
Chat-Bot/
├── .env
├── .gitignore
├── CMakeLists.txt
├── Dockerfile
├── docker-compose.yml
├── .vscode/
│   └── settings.json
├── app/
│   └── main.cpp
├── data/
│   └── conocimiento.txt
├── include/
│   ├── chatgpt.h
│   ├── db.h
│   ├── file_reader.h
│   ├── json.hpp
│   ├── logic.h
│   ├── parser.h
│   └── ui.h
├── migrations/
│   ├── V1__create_database.sql
│   ├── V2__create_main_tables.sql
│   ├── V3__insert_platforms_genres_moods.sql
│   ├── V4__insert_games.sql
│   ├── V5__insert_trivia_pt1.sql
│   └── V6__insert_scores.sql
├── src/
│   ├── chatgpt.cpp
│   ├── db.cpp
│   ├── file_reader.cpp
│   ├── logic.cpp
│   ├── parser.cpp
│   └── ui.cpp
└── tests
```

## 🗄️ Estructura de la Base de Datos

- **Platforms** (`id`, `name`)
- **Genres** (`id`, `name`)
- **Moods** (`id`, `name`)
- **Games** (`id`, `title`, `platform_id`, `genre_id`, `mood_id`, `release_date`)
- **Trivia** (`id`, `game_id`, `text`)
- **Scores** (`id`, `game_id`, `source`, `value`)


