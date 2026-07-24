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

ta