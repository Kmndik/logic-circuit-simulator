#include "componentlistwidget.h"
#include <QMouseEvent>

ComponentListWidget::ComponentListWidget(QWidget *parent)
        : QListWidget(parent)
{
    setSelectionMode(QAbstractItemView::SingleSelection);
    setMouseTracking(true);
}

void ComponentListWidget::mousePressEvent(QMouseEvent *event)
{
    QListWidget::mousePressEvent(event);

    if (event->button() == Qt::LeftButton) {
        QListWidgetItem *item = itemAt(event->pos());
        if (item) {
            QString componentType = item->data(Qt::UserRole).toString();
            emit componentSelected(componentType);
        }
    }
}