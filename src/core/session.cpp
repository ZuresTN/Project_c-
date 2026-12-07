#include "core/session.h"

#include <QCoreApplication>

// Access rules from the cahier des charges, table 3.
bool Session::canAccess(Module module) const
{
    if (module == Module::Accueil) {
        return true;
    }

    switch (role) {
    case Role::Administrateur:
        return true;
    case Role::Dispatcher:
        return module != Module::Livreurs;
    case Role::Livreur:
        return module == Module::Livraisons;
    }
    return false;
}

QString Session::roleLabel() const
{
    switch (role) {
    case Role::Administrateur:
        return QCoreApplication::translate("Session", "Administrateur");
    case Role::Dispatcher:
        return QCoreApplication::translate("Session", "Dispatcher");
    case Role::Livreur:
        return QCoreApplication::translate("Session", "Livreur");
    }
    return QString();
}
