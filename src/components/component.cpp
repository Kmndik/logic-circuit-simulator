#include "component.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QGraphicsScene>
#include <QCursor>
#include <QtMath>

Component::Component(QGraphicsItem *parent)
        : QGraphicsItem(parent)
        , m_type(Generic)
        , m_rotation(0)
        , m_mirroredH(false)
        , m_mirroredV(false)
        , m_selected(false)
        , m_width(80)
        , m_height(40)
{
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setAcceptHoverEvents(true);
    setZValue(1);
}

Component::~Component()
{
    clearPins();
}

