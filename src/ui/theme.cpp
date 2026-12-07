#include "ui/theme.h"

#include <QApplication>
#include <QFile>
#include <QFontDatabase>

namespace
{
QString g_headingFamily = QStringLiteral("Segoe UI");
const QString kBodyFamily = QStringLiteral("Segoe UI");
}

void Theme::apply(QApplication &app)
{
    const int fontId = QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/Oxanium.ttf"));
    const QStringList families = QFontDatabase::applicationFontFamilies(fontId);
    if (!families.isEmpty()) {
        g_headingFamily = families.first();
    }

    QFont base(kBodyFamily);
    base.setPointSize(10);
    app.setFont(base);

    QFile styleSheet(QStringLiteral(":/theme.qss"));
    if (styleSheet.open(QIODevice::ReadOnly | QIODevice::Text)) {
        app.setStyleSheet(QString::fromUtf8(styleSheet.readAll()));
    }
}

QFont Theme::heading(int pixelSize, QFont::Weight weight)
{
    QFont font(g_headingFamily);
    font.setPixelSize(pixelSize);
    font.setWeight(weight);
    return font;
}

QFont Theme::body(int pixelSize, QFont::Weight weight)
{
    QFont font(kBodyFamily);
    font.setPixelSize(pixelSize);
    font.setWeight(weight);
    return font;
}
