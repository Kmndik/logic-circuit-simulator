#include "pin.h"
#include <QGraphicsSceneHoverEvent>
#include <QCursor>
#include <QStyleOptionGraphicsItem>
#include "component.h"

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

QRectF Pin::boundingRect() const
{
    return QRectF(-PIN_HOVER_RADIUS, -PIN_HOVER_RADIUS,
                  PIN_HOVER_RADIUS * 2, PIN_HOVER_RADIUS * 2);
}

void Pin::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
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

    if (m_isMouseOver) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(QColor(255, 255, 0, 100));  // زرد شفاف
        painter->drawEllipse(QPointF(0, 0), PIN_HOVER_RADIUS, PIN_HOVER_RADIUS);
    }

    painter->setPen(QPen(Qt::black, 1.5));
    painter->setBrush(fillColor);
    painter->drawEllipse(QPointF(0, 0), PIN_RADIUS, PIN_RADIUS);

    if (m_type == PinType::INPUT) {
        painter->setPen(QPen(Qt::white, 1));
        painter->drawLine(-2, 0, 2, 0);
    } else if (m_type == PinType::OUTPUT) {
        painter->setPen(QPen(Qt::white, 1.5));
        painter->drawLine(-2, -2, 2, 2);
        painter->drawLine(-2, 2, 2, -2);
    }
}

void Pin::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    m_isMouseOver = true;
    setCursor(Qt::PointingHandCursor);
    emit hovered();
    update();
    QGraphicsObject::hoverEnterEvent(event);
}

void Pin::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    m_isMouseOver = false;
    setCursor(Qt::ArrowCursor);
    emit unhovered();
    update();
    QGraphicsObject::hoverLeaveEvent(event);
}