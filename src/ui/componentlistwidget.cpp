#include "componentlistwidget.h"
#include <QDrag>
#include <QDataStream>
#include <QByteArray>

#include <QIODevice>
#include <QPainter>
#include <QPixmap>

ComponentListWidget::ComponentListWidget(QWidget *parent)
        : QListWidget(parent)
{
    setDragEnabled(true);
    setDragDropMode(QAbstractItemView::DragOnly);
}

QStringList ComponentListWidget::mimeTypes() const
{
    return QStringList() << "application/x-component";
}

QMimeData* ComponentListWidget::mimeData(const QList<QListWidgetItem*> &items) const
{
    QMimeData *mimeData = new QMimeData();

    if (!items.isEmpty()) {
        QByteArray itemData;
        QDataStream dataStream(&itemData, QIODevice::WriteOnly);

        QString itemType = items.first()->data(Qt::UserRole).toString();
        dataStream << itemType;

        mimeData->setData("application/x-component", itemData);
    }

    return mimeData;
}

void ComponentListWidget::startDrag(Qt::DropActions supportedActions)
{
    QListWidgetItem *item = currentItem();
    if (!item) return;

    QMimeData *mimeData = this->mimeData(QList<QListWidgetItem*>() << item);

    QDrag *drag = new QDrag(this);
    drag->setMimeData(mimeData);

    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setPen(Qt::black);
    painter.drawText(pixmap.rect(), Qt::AlignCenter, item->text());
    painter.end();
    drag->setPixmap(pixmap);

    drag->exec(supportedActions);
}