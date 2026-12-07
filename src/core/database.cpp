#include "core/database.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QSqlError>
#include <QStringList>

namespace
{
const char *const kConnectionName = "smartDelivery";
QString g_lastError;

QString tr(const char *text)
{
    return QCoreApplication::translate("Database", text);
}

// Makes Oracle's client DLLs loadable even if the app was started before
// Windows picked up ORACLE_HOME and PATH.
void configureOracleClient()
{
    QString oracleHome = qEnvironmentVariable("ORACLE_HOME");
    if (oracleHome.isEmpty()) {
        QSettings oracleKey(QStringLiteral("HKEY_LOCAL_MACHINE\\SOFTWARE\\ORACLE\\KEY_XE"),
                            QSettings::NativeFormat);
        oracleHome = oracleKey.value(QStringLiteral("ORACLE_HOME")).toString();
    }
    if (oracleHome.isEmpty()) {
        return;
    }

    qputenv("ORACLE_HOME", oracleHome.toLocal8Bit());
    if (qEnvironmentVariableIsEmpty("ORACLE_SID")) {
        qputenv("ORACLE_SID", "XE");
    }

    const QString oracleBin = QDir::toNativeSeparators(QDir(oracleHome).filePath("bin"));
    QString path = qEnvironmentVariable("PATH");
    const QStringList entries = path.split(';', Qt::SkipEmptyParts);
    for (const QString &entry : entries) {
        if (entry.compare(oracleBin, Qt::CaseInsensitive) == 0) {
            return;
        }
    }
    qputenv("PATH", (path + ';' + oracleBin).toLocal8Bit());
}

QString findConfigFile()
{
    const QStringList candidates = {
        QDir(QCoreApplication::applicationDirPath()).filePath("config.ini"),
        QDir::current().filePath("config.ini"),
        QDir(QStringLiteral(SMART_DELIVERY_SOURCE_DIR)).filePath("config.ini"),
    };
    for (const QString &candidate : candidates) {
        if (QFileInfo::exists(candidate)) {
            return candidate;
        }
    }
    return QString();
}

bool isSafeValue(const QString &value)
{
    return !value.contains(';') && !value.contains('{') && !value.contains('}')
        && !value.contains('\r') && !value.contains('\n');
}
}

bool Database::open()
{
    close();
    configureOracleClient();

    const QString configFile = findConfigFile();
    if (configFile.isEmpty()) {
        g_lastError = tr("config.ini introuvable : copiez config.example.ini en config.ini.");
        return false;
    }

    QSettings config(configFile, QSettings::IniFormat);
    const QString driver = config.value("oracle/driver", "Oracle in XE").toString().trimmed();
    const QString host = config.value("oracle/host", "127.0.0.1").toString().trimmed();
    const int port = config.value("oracle/port", 1521).toInt();
    const QString service = config.value("oracle/service", "XE").toString().trimmed();
    const QString user = config.value("oracle/user").toString().trimmed();
    const QString password = config.value("oracle/password").toString();

    if (user.isEmpty() || password.isEmpty()) {
        g_lastError = tr("config.ini : renseignez user et password.");
        return false;
    }
    for (const QString &value : {driver, host, service, user, password}) {
        if (!isSafeValue(value)) {
            g_lastError = tr("config.ini : les valeurs ne peuvent pas contenir ; { } "
                             "ni de saut de ligne.");
            return false;
        }
    }

    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QODBC"), kConnectionName);
    if (!db.isValid()) {
        g_lastError = tr("Le pilote Qt QODBC est introuvable.");
        return false;
    }

    // Oracle XE 11g's ODBC driver reads Qt's braced UID/PWD values literally,
    // so the credentials go into the connection string unbraced.
    db.setDatabaseName(QStringLiteral("DRIVER={%1};DBQ=//%2:%3/%4;UID=%5;PWD=%6")
                           .arg(driver, host)
                           .arg(port)
                           .arg(service, user, password));
    if (!db.open()) {
        g_lastError = db.lastError().text();
        return false;
    }

    g_lastError.clear();
    return true;
}

void Database::close()
{
    if (!QSqlDatabase::contains(kConnectionName)) {
        return;
    }
    {
        QSqlDatabase db = QSqlDatabase::database(kConnectionName, false);
        db.close();
    }
    QSqlDatabase::removeDatabase(kConnectionName);
}

bool Database::isOpen()
{
    return QSqlDatabase::contains(kConnectionName)
        && QSqlDatabase::database(kConnectionName, false).isOpen();
}

QSqlDatabase Database::connection()
{
    return QSqlDatabase::database(kConnectionName, false);
}

QString Database::lastError()
{
    return g_lastError;
}
