#include "core/database.h"
#include "ui/appwindow.h"
#include "ui/theme.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Smart Delivery"));

    Theme::apply(app);

    // The template still opens without a database; the top bar shows the state.
    Database::open();

    AppWindow window;
    window.show();

    const int result = app.exec();
    Database::close();
    return result;
}
