#ifndef COMPONENTLISTWIDGET_H
#define COMPONENTLISTWIDGET_H

#include <QListWidget>

class ComponentListWidget : public QListWidget
{
Q_OBJECT

public:
    explicit ComponentListWidget(QWidget *parent = nullptr);

signals:
    void componentSelected(const QString &componentType);

protected:
    void mousePressEvent(QMouseEvent *event) override;
};

#endif