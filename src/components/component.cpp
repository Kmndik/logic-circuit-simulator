#include "component.h"
#include "pin.h"
#include "wire.h"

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
        if (pin->name() == name) {
            return pin;
        }
    }
    return nullptr;
}

void Component::rotate(int degrees)
{
    int normalized = ((degrees % 360) + 360) % 360;
    if (normalized % 90 != 0) return;

    prepareGeometryChange();
    m_rotation = (m_rotation + normalized) % 360;
    updatePinTransforms();
    update();
}

void Component::mirrorHorizontal()
{
    prepareGeometryChange();
    m_mirroredH = !m_mirroredH;
    updatePinTransforms();
    update();
}

void Component::mirrorVertical()
{
    prepareGeometryChange();
    m_mirroredV = !m_mirroredV;
    updatePinTransforms();
    update();
}

void Component::updatePinTransforms()
{
    for (Pin *pin : m_pins) {
        QPointF p = pin->basePosition();

        if (m_mirroredH) p.setX(-p.x());
        if (m_mirroredV) p.setY(-p.y());

        for (int i = 0; i < m_rotation / 90; ++i)
            p = QPointF(p.y(), -p.x());

        pin->setPos(p);
    }
}

QVariant Component::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionHasChanged) {
        for (int i = 0; i < m_pins.size(); ++i) {
            Pin *pin = m_pins.at(i);
            int wireCount = pin->connectedWires().size();
            for (int j = 0; j < wireCount; ++j) {
                pin->connectedWires().at(j)->buildOrthogonalPath();
            }
        }
    }
    return QGraphicsItem::itemChange(change, value);
}

void Component::snapToGrid(int gridSize)
{
    QPointF currentPos = pos();
    qreal snappedX = qRound(currentPos.x() / gridSize) * gridSize;
    qreal snappedY = qRound(currentPos.y() / gridSize) * gridSize;
    setPos(snappedX, snappedY);
}

void Component::setSelected(bool selected)
{
    m_selected = selected;
    update();
}

QJsonObject Component::toJson() const
{
    QJsonObject obj;
    obj["name"] = m_name;
    obj["type"] = m_type;
    obj["x"] = pos().x();
    obj["y"] = pos().y();
    obj["rotation"] = m_rotation;
    obj["mirroredH"] = m_mirroredH;
    obj["mirroredV"] = m_mirroredV;
    return obj;
}

void Component::fromJson(const QJsonObject &json)
{
    m_name = json["name"].toString();
    m_type = static_cast<ComponentType>(json["type"].toInt());
    setPos(json["x"].toDouble(), json["y"].toDouble());
    m_rotation = json["rotation"].toInt();
    m_mirroredH = json["mirroredH"].toBool();
    m_mirroredV = json["mirroredV"].toBool();
}

QRectF Component::boundingRect() const
{
    qreal extra = 5.0;
    return QRectF(-m_width / 2 - extra, -m_height / 2 - extra,
                  m_width + extra * 2, m_height + extra * 2);
}

QPainterPath Component::shape() const
{
    QPainterPath path;
    path.addRect(boundingRect());
    return path;
}

void Component::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->setRenderHint(QPainter::Antialiasing);

    painter->save();

    if (m_mirroredH) {
        painter->scale(-1, 1);
    }
    if (m_mirroredV) {
        painter->scale(1, -1);
    }
    painter->rotate(m_rotation);

    drawComponent(painter);

    painter->restore();

    if (m_selected || (option->state & QStyle::State_Selected)) {
        painter->setPen(QPen(QColor(0, 120, 215), 2, Qt::DashLine));
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(boundingRect().adjusted(2, 2, -2, -2));
    }

    painter->setPen(Qt::black);
    QFont font = painter->font();
    font.setPointSize(8);
    painter->setFont(font);

    QRectF textRect = boundingRect();
    textRect.moveTop(boundingRect().bottom() + 2);
    painter->drawText(textRect, Qt::AlignHCenter | Qt::AlignTop, m_name);

    if (m_type != ComponentType::Wire) {
        if (m_selected || (option->state & QStyle::State_Selected)) {
            painter->setPen(QPen(QColor(0, 120, 215), 2, Qt::DashLine));
            painter->setBrush(Qt::NoBrush);
            painter->drawRect(boundingRect().adjusted(2, 2, -2, -2));
        }

        painter->setPen(Qt::black);
        QFont font = painter->font();
        font.setPointSize(8);
        painter->setFont(font);
        QRectF textRect = boundingRect();
        textRect.moveTop(boundingRect().bottom() + 2);
        painter->drawText(textRect, Qt::AlignHCenter | Qt::AlignTop, m_name);
    }
}

void Component::addPin(Pin *pin)
{
    if (pin) {
        pin->setParentItem(this);
        m_pins.append(pin);
    }
}

void Component::clearPins()
{
    qDeleteAll(m_pins);
    m_pins.clear();
}