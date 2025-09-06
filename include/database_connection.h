#ifndef DATABASE_CONNECTION_H
#define DATABASE_CONNECTION_H

#include <mysql/mysql.h>
#include <string>
#include <memory>
#include <stdexcept>

class DatabaseConnection
{
private:
    MYSQL *conn;
    static DatabaseConnection *instance;

    // Private constructor for singleton pattern
    DatabaseConnection();

public:
    // Delete copy constructor and assignment operator
    DatabaseConnection(const DatabaseConnection &) = delete;
    DatabaseConnection &operator=(const DatabaseConnection &) = delete;

    static DatabaseConnection *getInstance();

    // Database operations
    bool connect(const std::string &host, const std::string &user,
                 const std::string &password, const std::string &database);
    bool disconnect();
    bool executeQuery(const std::string &query);
    MYSQL_RES *getResult(const std::string &query);

    // Destructor
    ~DatabaseConnection();
};

#endif // DATABASE_CONNECTION_H
