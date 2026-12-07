#include "ui/widgets/pixelart.h"

#include "ui/theme.h"

#include <QPainter>

const QStringList &PixelArt::van()
{
    static const QStringList art = {
        QStringLiteral(".########################..........."),
        QStringLiteral("#WWWWWWWWWWWWWWWWWWWWWWWW#.........."),
        QStringLiteral("#WWWWWWWWWWWWWWWWWWW#KKKKK#........."),
        QStringLiteral("#WWWWWWWGGGWWGGGWWWW#KKKKKK#........"),
        QStringLiteral("#WWWWWWGGGWWGGGWWWWW#KKKKKKK#......."),
        QStringLiteral("#WWWWWGGGWWGGGWWWWWW#KKKKKKKK#......"),
        QStringLiteral("#WWWWGGGWWGGGWWWWWWW#KKKKKKKKK#....."),
        QStringLiteral("#WWWGGGWWGGGWWWWWWWW###############."),
        QStringLiteral("#WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW#"),
        QStringLiteral("#WWWWWWWWWWWWWWWWWWWWWWWWWWWWWW##WW#"),
        QStringLiteral("#WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW#"),
        QStringLiteral("#WWWWW####WWWWWWWWWWWWWWW####WWWWWW#"),
        QStringLiteral("#WWWW######WWWWWWWWWWWWW######WWWWW#"),
        QStringLiteral("#######WW#################WW########"),
        QStringLiteral(".....##WW##.............##WW##......"),
        QStringLiteral(".....######.............######......"),
        QStringLiteral("......####...............####......."),
    };
    return art;
}

const QStringList &PixelArt::parcel()
{
    static const QStringList art = {
        QStringLiteral("..############.."),
        QStringLiteral(".#WWWWW##WWWWW#."),
        QStringLiteral("#WWWWWW##WWWWWW#"),
        QStringLiteral("################"),
        QStringLiteral("#WWWWWW##WWWWWW#"),
        QStringLiteral("#WWWWWW##WWWWWW#"),
        QStringLiteral("#WWWWWWWWWWWWWW#"),
        QStringLiteral("#WWWWWWWWWWWWWW#"),
        QStringLiteral("#W####WWWWWWWWW#"),
        QStringLiteral("#WWWWWWWWWWWWWW#"),
        QStringLiteral("#W###WWWWWWWWWW#"),
        QStringLiteral("#WWWWWWWWWWWWWW#"),
        QStringLiteral("################"),
    };
    return art;
}

QSizeF PixelArt::size(const QStringList &art, qreal pixel)
{
    int columns = 0;
    for (const QString &row : art) {
        columns = qMax(columns, int(row.size()));
    }
    return QSizeF(columns * pixel, art.size() * pixel);
}

void PixelArt::draw(QPainter &painter, const QStringList &art, const QPointF &topLeft, qreal pixel)
{
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setPen(Qt::NoPen);

    for (int y = 0; y < art.size(); ++y) {
        const QString &row = art.at(y);
        for (int x = 0; x < row.size(); ++x) {
            QColor color;
            switch (row.at(x).unicode()) {
            case '#': color = Theme::ink; break;
            case 'W': color = Theme::card; break;
            case 'G': color = Theme::mint; break;
            case 'K': color = QColor(0x1E, 0x1E, 0x24); break;
            case 'P': color = Theme::pink; break;
            case 'L': color = Theme::periwinkle; break;
            default: continue;
            }
            // Overlap neighbours slightly so no seams show at fractional scales.
            painter.fillRect(QRectF(topLeft.x() + x * pixel, topLeft.y() + y * pixel,
                                    pixel + 0.5, pixel + 0.5),
                             color);
        }
    }
    painter.restore();
}
