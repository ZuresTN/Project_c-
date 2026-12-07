#pragma once

#include "core/session.h"

#include <QString>

class AuthService
{
public:
    // Fills `session` and returns true when the credentials are accepted.
    static bool authenticate(const QString &login, const QString &password,
                             Session *session, QString *error);
};
