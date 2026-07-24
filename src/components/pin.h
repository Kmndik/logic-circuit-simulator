#ifndef PIN_H
#define PIN_H

#include <QGraphicsObject>
#include <QPainter>
#include <QList>

class Component;
class Wire;

enum class PinType {
    INPUT,
    OUTPUT,
    BIDIRECTIONAL
};

enum class LogicState {
    LOW,        // 0V
    HIGH,       // 5V
    UNDEFINED   // Floating
};

class Pin : public QGraphicsObject
{
Q_OBJECT

public:
    explicit Pin(const QString &name, PinType type, Component *parent);

    // ویژگی‌ها
    QString name() const { return m_name; }
    PinType type() const { return m_type; }
    LogicState state() const { return m_state; }
    Component* parentComponent() const { return m_parentComponent; }

    // تنظیمات
    void setState(LogicState state);
    void setRelativePosition(const QPointF &pos);
    QPointF relativePosition() const { return m_relativePos; }

    // اتصالات
    void connectWire(Wire *wire);
    void disconnectWire(Wire *wire);
    QList<Wire*> connectedWires() const { return m_connectedWires; }
    bool isConnected() const { return !m_connectedWires.isEmpty(); }

    // تشخیص ماوس
    bool isMouseOver() const { return m_isMouseOver; }

    // QGraphicsItem interface
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

signals:
    void stateChanged(LogicState newState);
    void hovered();
    void unhovered();

protected:
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;

private:
    QString m_name;
    PinType m_type;
    LogicState m_state;
    QPointF m_relativePos;  // موقعیت نسبت به کامپوننت والد
    Component *m_parentComponent;
    QList<Wire*> m_connectedWires;

    bool m_isMouseOver;

    static constexpr qreal PIN_RADIUS = 4.0;
    static constexpr qreal PIN_HOVER_RADIUS = 8.0;
};

#endif // PIN_H