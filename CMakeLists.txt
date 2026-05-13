 cmake_minimum_required(VERSION 3.10)
 project(mi_programa)
 set(CMAKE_CXX_STANDARD 17)

 # Conector MySQL
 find_library(MYSQLCPPCONN mysqlcppconn)
 include_directories(/usr/include/cppconn)


# Encuentro libcurl y mysqlcppconn
find_package(CURL REQUIRED)
include_directories(${CURL_INCLUDE_DIRS})

# Añadimos también el include/ de nuestro proyecto (para json.hpp y chatgpt.h)
include_directories(
    ${CURL_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/include
)

# Fuente principal
set(SRC
    app/main.cpp
    src/ui.cpp
    src/db.cpp
    src/file_reader.cpp
    src/parser.cpp
    src/logic.cpp
    src/chatgpt.cpp
)

add_executable(mi_programa ${SRC})
target_link_libraries(mi_programa
    PRIVATE ${MYSQLCPPCONN}
            CURL::libcurl
)
