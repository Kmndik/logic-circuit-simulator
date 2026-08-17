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
    setFlag(QGraphicsItem::ItemIsMovable, false);
}

void Wire::buildOrthogonalPath()
{
    m_points.clear();

    if (m_startPin && m_endPin) {
        QPointF s = m_startPin->scenePos();
        QPointF e = m_endPin->scenePos();

        if (qAbs(s.x() - e.x()) > 1 && qAbs(s.y() - e.y()) > 1)
            m_points.append(QPointF(e.x(), s.y()));
    }
    refresh();
}

void Wire::refresh()
{
    prepareGeometryChange();
    update();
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

QRectF Wire::boundingRect() const
{
    if (!m_startPin || !m_endPin) {
        return QRectF();
    }

    QPointF start = m_startPin->scenePos();
    QPointF end = m_endPin->scenePos();

    QRectF rect = QRectF(start, end).normalized();

    for (const QPointF &p : m_points) {
        rect = rect.united(QRectF(p, p));
    }

    return rect.adjusted(-5, -5, 5, 5);
}

QPainterPath Wire::shape() const
{
    QPainterPath path;

    if (!m_startPin || !m_endPin) {
        return path;
    }

    QPointF start = m_startPin->scenePos();
    path.moveTo(start);

    for (const QPointF &p : m_points) {
        path.lineTo(p);
    }

    path.lineTo(m_endPin->scenePos());

    QPainterPathStroker stroker;
    stroker.setWidth(8);
    return stroker.createStroke(path);
}

void Wire::drawComponent(QPainter *painter)
{
    if (!m_startPin || !m_endPin) {
        return;
    }

    QPointF start = m_startPin->scenePos();
    QPointF end = m_endPin->scenePos();

    QColor wireColor;
    LogicState state = m_startPin->state();

    switch (state) {
        case LogicState::HIGH:
            wireColor = QColor(220, 50, 50);
            break;
        case LogicState::LOW:
            wireColor = QColor(0, 120, 215);
            break;
        case LogicState::UNDEFINED:
        default:
            wireColor = QColor(80, 80, 80);
    }

    painter->setPen(QPen(wireColor, 2.5));
    painter->setBrush(Qt::NoBrush);

    QPainterPath path;
    path.moveTo(mapFromScene(start));

    for (const QPointF &p : m_points) {
        path.lineTo(mapFromScene(p));
    }

    path.lineTo(mapFromScene(end));
    painter->drawPath(path);
}