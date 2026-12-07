#pragma once

#include <QString>

enum class Role { Administrateur, Dispatcher, Livreur };

enum class Module { Accueil, Commandes, Reclamations, Livraisons, Clients, Livreurs };

struct Session
{
    QString login;
    Role role = Role::Dispatcher;
    int idLivreur = -1; // LIVREUR.id_livreur for the Livreur profile, otherwise -1

    bool canAccess(Module module) const;
    QString roleLabel() const;
};
