#include "ui/widgets/toast.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QPropertyAnimation>
#include <QTimer>

namespace
{
const int kMargin = 24;
}

void Toast::notify(QWidget *anchor, const QString &message, Kind kind)
{
    QWidget *host = anchor->window();
    const QList<Toast *> previous = host->findChildren<Toast *>(Qt::FindDirectChildrenOnly);
    for (Toast *toast : previous) {
        delete toast;
    }

    auto *toast = new Toast(host, message, kind);
    toast->adjustSize();
    const QPoint rest = toast->restPosition();
    toast->move(rest.x(), host->height());
    toast->show();
    toast->raise();

    auto *slideIn = new QPropertyAnimation(toast, "pos", toast);
    slideIn->setDuration(320);
    slideIn->setStartValue(toast->pos());
    slideIn->setEndValue(rest);
    slideIn->setEasingCurve(QEasingCurve::OutBack);
    slideIn->start(QAbstractAnimation::DeleteWhenStopped);

    QTimer::singleShot(2800, toast, &Toast::dismiss);
}

Toast::Toast(QWidget *host, const QString &message, Kind kind)
    : QFrame(host)
{
    setObjectName(QStringLiteral("toast"));
    setAttribute(Qt::WA_StyledBackground);

    auto *dot = new QLabel(this);
    dot->setObjectName(QStringLiteral("toastDot"));
    dot->setProperty("kind", kind == Success ? "success" : kind == Error ? "error" : "info");
    dot->setFixedSize(10, 10);

    auto *label = new QLabel(message, this);

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(16, 13, 20, 13);
    layout->setSpacing(10);
    layout->addWidget(dot);
    layout->addWidget(label);

    host->installEventFilter(this);
}

// Keeps the toast in its corner while the window is resized.
bool Toast::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == parentWidget() && event->type() == QEvent::Resize) {
        move(restPosition());
    }
    return QFrame::eventFilter(watched, event);
}

QPoint Toast::restPosition() const
{
    const QWidget *host = parentWidget();
    return QPoint(host->width() - width() - kMargin, host->height() - height() - kMargin);
}

void Toast::dismiss()
{
    auto *slideOut = new QPropertyAnimation(this, "pos", this);
    slideOut->setDuration(240);
    slideOut->setStartValue(pos());
    slideOut->setEndValue(QPoint(x(), parentWidget()->height()));
    slideOut->setEasingCurve(QEasingCurve::InCubic);
    connect(slideOut, &QAbstractAnimation::finished, this, &QObject::deleteLater);
    slideOut->start();
}
