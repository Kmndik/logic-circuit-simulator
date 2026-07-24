#include "pin.h"
#include <QGraphicsSceneHoverEvent>
#include <QCursor>
#include <QStyleOptionGraphicsItem>

Pin::Pin(const QString &name, PinType type, Component *parent)
        : QGraphicsObject(parent)
        , m_name(name)
        , m_type(type)
        , m_state(LogicState::UNDEFINED)
        , m_relativePos(0, 0)
        , m_parentComponent(parent)
        , m_isMouseOver(false)
{
    setAcceptHoverEvents(true);
    setZValue(10);
    setFlag(QGraphicsItem::ItemSendsScenePositionChanges);
}

void Pin::setState(LogicState state)
{
    if (m_state != state) {
        m_state = state;
        emit stateChanged(state);
        update();
    }
}

void Pin::setRelativePosition(const QPointF &pos)
{
    prepareGeometryChange();
    m_relativePos = pos;
    setPos(pos);
}

QRectF Pin::boundingRect() const
{
    return QRectF(-PIN_HOVER_RADIUS, -PIN_HOVER_RADIUS,
                  PIN_HOVER_RADIUS * 2, PIN_HOVER_RADIUS * 2);
}

void Pin::connectWire(Wire *wire)
{
    if (wire && !m_connectedWires.contains(wire)) {
        m_connectedWires.append(wire);
    }
}

void Pin::disconnectWire(Wire *wire)
{
    m_connectedWires.removeAll(wire);
}

void Pin::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->setRenderHint(QPainter::Antialiasing);

    QColor fillColor;
    switch (m_state) {
        case LogicState::LOW:
            fillColor = QColor(0, 120, 215);
            break;
        case LogicState::HIGH:
            fillColor = QColor(220, 50, 50);
            break;
        case LogicState::UNDEFINED:
            fillColor = QColor(150, 150, 150);
            break;
    }
// TODO : the code is incomplete
}