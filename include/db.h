#pragma once
#include <cppconn/driver.h>
#include <cppconn/connection.h>

/// getConnection
///   - Lee las credenciales (host, usuario, pass, BD) de variables de entorno o constantes
///   - Retorna un puntero a sql::Connection
///   - Lanza sql::SQLException si algo falla
sql::Connection* getConnection();
