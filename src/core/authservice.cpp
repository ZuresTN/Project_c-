#include "core/authservice.h"

#include <QCoreApplication>

// TEMPLATE STUB - NOT REAL AUTHENTICATION.
// The login name alone selects the profile and the password is not checked.
// Replace this body with a prepared query on UTILISATEUR that compares the
// SHA-256 hex digest of the password (QCryptographicHash) with mot_de_passe,
// then fills session->role and session->idLivreur from the row.
bool AuthService::authenticate(const QString &login, const QString &password,
                               Session *session, QString *error)
{
    const QString name = login.trimmed().toLower();

    if (name.isEmpty() || password.isEmpty()) {
        *error = QCoreApplication::translate("AuthService",
                                             "Saisissez le login et le mot de passe.");
        return false;
    }

    if (name == QLatin1String("admin")) {
        session->role = Role::Administrateur;
    } else if (name == QLatin1String("dispatcher")) {
        session->role = Role::Dispatcher;
    } else if (name == QLatin1String("livreur")) {
        session->role = Role::Livreur;
    } else {
        *error = QCoreApplication::translate("AuthService", "Login ou mot de passe incorrect.");
        return false;
    }

    session->login = name;
    session->idLivreur = -1;
    return true;
}
