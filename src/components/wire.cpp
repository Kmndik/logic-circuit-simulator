#include "wire.h"
#include "pin.h"
#include <QPainter>
#include <QPainterPath>
#include <QStyleOptionGraphicsItem>

Wire::Wire(QGraphicsItem *parent)
        : Component(parent)
        , m_startPin(nullptr)
        , m_endPin(nullptr)
{
    m_type = Component::Wire;
    setFlag(QGraphicsItem::ItemIsSelectable);
    setZValue(0);
}

void Wire::setStartPin(Pin *pin)
{
    if (m_startPin) {
        m_startPin->disconnectWire(this);
    }

    m_startPin = pin;

    if (pin) {
        pin->connectWire(this);
    }

    update();
}

void Wire::setEndPin(Pin *pin)
{
    if (m_endPin) {
        m_endPin->disconnectWire(this);
    }

    m_endPin = pin;

    if (pin) {
        pin->connectWire(this);
    }

    update();
}

void Wire::addPoint(const QPointF &point)
{
    m_points.append(point);
    update();
}

void Wire::clearPoints()
{
    m_points.clear();
    update();
}

void Wire::updateLogic()
{
    if (m_startPin && m_endPin) {
        LogicState state = m_startPin->state();
        m_endPin->setState(state);
    }
}

