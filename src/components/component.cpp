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

void Component::setName(const QString &name)
{
    m_name = name;
}

Pin* Component::pinByName(const QString &name) const
{
    for (Pin *pin : m_pins) {
        if (pin->name() == name)
            return pin;
    }
    return nullptr;
}

void Component::setSelected(bool selected)
{
    m_selected = selected;
    update();
}

void Component::rotate(int degrees)
{
    int normalized = (degrees % 360 + 360) % 360;
    if (normalized % 90 != 0)
        return;

    prepareGeometryChange();
    m_rotation = normalized;
    update();

    if (scene())
        scene()->update();
}

void Component::mirrorHorizontal()
{
    prepareGeometryChange();
    m_mirroredH = !m_mirroredH;
    update();
}

void Component::mirrorVertical()
{
    prepareGeometryChange();
    m_mirroredV = !m_mirroredV;
    update();
}
