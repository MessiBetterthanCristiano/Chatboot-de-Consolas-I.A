// src/db.cpp
#include "db.h"
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cstdlib>  // getenv
#include <iostream> // cerr, endl

/**
 * getConnection()
 *   - Usa la instancia singleton del driver MySQL.
 *   - Conecta al host hardcodeado tcp://db:3306
 *   - Usuario y clave hardcodeados ("usuario"/"usuariopass")
 *   - Selecciona el schema "videogames_db"
 *   - Lanza sql::SQLException si algo falla
 */
sql::Connection *getConnection()
{
    // 1) Instancia única del driver
    static sql::Driver *driver = get_driver_instance();

    sql::Connection *conn = nullptr;
    try
    {
        // 2) Abrir la conexión con credenciales conocidas
        conn = driver->connect(
            "tcp://db:3306", // host MySQL dentro del stack de Docker
            "usuario",       // usuario creado en docker-compose
            "usuariopass"    // contraseña del usuario
        );

        // 3) Seleccionar la base de datos ya migrada
        conn->setSchema("videogames_db");
    }
    catch (const sql::SQLException &e)
    {
        // 4) Si falla, relanzamos para que quien llame pueda manejarlo
        std::cerr
            << "[DB ERROR] Code: " << e.getErrorCode()
            << " SQLState: " << e.getSQLState()
            << " Msg: " << e.what() << std::endl;
        throw;
    }

    return conn;
}