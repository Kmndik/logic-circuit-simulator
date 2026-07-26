#ifndef COMPONENTLISTWIDGET_H
#define COMPONENTLISTWIDGET_H

#include <QListWidget>
#include <QMimeData>

class ComponentListWidget : public QListWidget
{
Q_OBJECT

public:
    explicit ComponentListWidget(QWidget *parent = nullptr);

protected:
    void startDrag(Qt::DropActions supportedActions) override;
    QMimeData* mimeData(const QList<QListWidgetItem*> &items) const override;
    QStringList mimeTypes() const override;
};

#endif