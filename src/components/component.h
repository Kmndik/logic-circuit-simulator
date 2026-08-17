#ifndef COMPONENT_H
#define COMPONENT_H

#include <QGraphicsItem>
#include <QList>
#include <QJsonObject>
#include "pin.h"

class Component : public QGraphicsItem
{
public:
    enum ComponentType {
        Generic,
        LogicGate,
        Resistor,
        Capacitor,
        Inductor,
        VoltageSource,
        Ground,
        LED,
        Switch,
        Wire
    };

    explicit Component(QGraphicsItem *parent = nullptr);
    virtual ~Component();

    QString name() const { return m_name; }
    void setName(const QString &name);

    ComponentType componentType() const { return m_type; }

    QList<Pin*> pins() const { return m_pins; }
    Pin* pinByName(const QString &name) const;

    void rotate(int degrees);
    void mirrorHorizontal();
    void mirrorVertical();

    int rotationDegrees() const { return m_rotation; }
    bool isMirroredH() const { return m_mirroredH; }
    bool isMirroredV() const { return m_mirroredV; }

    void snapToGrid(int gridSize);

    bool isSelected() const { return m_selected; }
    void setSelected(bool selected);

    virtual QJsonObject toJson() const;
    virtual void fromJson(const QJsonObject &json);

    virtual void updateLogic() {}

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    QPainterPath shape() const override;

protected:
    virtual void drawComponent(QPainter *painter) = 0;
    virtual void setupPins() = 0;

    void addPin(Pin *pin);
    void clearPins();

    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;
    void updatePinTransforms();
    QString m_name;
    ComponentType m_type;
    QList<Pin*> m_pins;

    int m_rotation;
    bool m_mirroredH;
    bool m_mirroredV;
    bool m_selected;

    qreal m_width;
    qreal m_height;
};

#endif