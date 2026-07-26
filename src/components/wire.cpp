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


