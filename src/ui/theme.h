#pragma once

#include <QColor>
#include <QFont>

class QApplication;

// Colours are mirrored in resources/theme.qss.
namespace Theme
{
inline const QColor ink(0x0B, 0x0B, 0x0C);
inline const QColor page(0xF1, 0xF1, 0xF3);
inline const QColor card(0xFF, 0xFF, 0xFF);
inline const QColor muted(0x8A, 0x8A, 0x94);
inline const QColor line(0xE3, 0xE3, 0xE8);
inline const QColor mint(0x8E, 0xF5, 0xB5);
inline const QColor pink(0xF5, 0x8C, 0xC0);
inline const QColor lavender(0xD5, 0xD8, 0xFA);
inline const QColor periwinkle(0xA9, 0xB4, 0xF7);

// Loads the bundled font and the style sheet.
void apply(QApplication &app);

// Squared display font used for titles and numbers.
QFont heading(int pixelSize, QFont::Weight weight = QFont::DemiBold);
QFont body(int pixelSize, QFont::Weight weight = QFont::Normal);
}
