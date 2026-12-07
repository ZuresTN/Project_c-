#pragma once

#include <QSqlDatabase>
#include <QString>

// Shared Oracle connection for every module (QODBC + "Oracle in XE" driver).
//
//     QSqlQuery query(Database::connection());
//     query.prepare("SELECT nom FROM CLIENT WHERE id_client = :id");
//     query.bindValue(":id", id);
class Database
{
public:
    // Reads config.ini and opens the connection. Safe to call again to retry.
    static bool open();
    static void close();

    static bool isOpen();
    static QSqlDatabase connection();
    static QString lastError();
};
