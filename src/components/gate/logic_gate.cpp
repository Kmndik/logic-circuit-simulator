#include "logic_gate.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

LogicGate::LogicGate(GateType type, QGraphicsItem *parent)
        : Component(parent)
        , m_gateType(type)
{
    m_type = Component::LogicGate;
    m_width = 60;
    m_height = 40;

    setupPins();
}

void LogicGate::setupPins()
{
    clearPins();

    switch (m_gateType) {
        case AND:
        case OR:
        case XOR:
        case NAND:
        case NOR:
        case XNOR: {

            Pin *in1 = new Pin("A", PinType::INPUT, this);
            in1->setRelativePosition(QPointF(-m_width / 2, -m_height / 4));
            addPin(in1);

            Pin *in2 = new Pin("B", PinType::INPUT, this);
            in2->setRelativePosition(QPointF(-m_width / 2, m_height / 4));
            addPin(in2);

            Pin *out = new Pin("Y", PinType::OUTPUT, this);
            out->setRelativePosition(QPointF(m_width / 2, 0));
            addPin(out);
            break;
        }
        case NOT: {
            Pin *in = new Pin("A", PinType::INPUT, this);
            in->setRelativePosition(QPointF(-m_width / 2, 0));
            addPin(in);

            Pin *out = new Pin("Y", PinType::OUTPUT, this);
            out->setRelativePosition(QPointF(m_width / 2, 0));
            addPin(out);
            break;
        }
    }
}

LogicState LogicGate::computeOutput()
{
    QList<LogicState> inputs;
    for (Pin *pin : m_pins) {
        if (static_cast<PinType>(pin->type()) == PinType::INPUT) {
            inputs.append(pin->state());
        }
    }

    for (LogicState s : inputs) {
        if (s == LogicState::UNDEFINED) {
            return LogicState::UNDEFINED;
        }
    }

    bool result = false;

    switch (m_gateType) {
        case AND:
            result = (inputs[0] == LogicState::HIGH) && (inputs[1] == LogicState::HIGH);
            break;
        case OR:
            result = (inputs[0] == LogicState::HIGH) || (inputs[1] == LogicState::HIGH);
            break;
        case NOT:
            result = (inputs[0] == LogicState::LOW);
            break;
        case XOR:
            result = (inputs[0] != inputs[1]) &&
                     (inputs[0] != LogicState::UNDEFINED);
            break;
        case NAND:
            result = !((inputs[0] == LogicState::HIGH) && (inputs[1] == LogicState::HIGH));
            break;
        case NOR:
            result = !((inputs[0] == LogicState::HIGH) || (inputs[1] == LogicState::HIGH));
            break;
        case XNOR:
            result = (inputs[0] == inputs[1]);
            break;
    }

    return result ? LogicState::HIGH : LogicState::LOW;
}

void LogicGate::updateLogic()
{
    LogicState output = computeOutput();
    for (Pin *pin : m_pins) {
        if (static_cast<PinType>(pin->type()) == PinType::OUTPUT) {
            pin->setState(output);
        }
    }
}

void LogicGate::drawComponent(QPainter *painter)
{
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QColor(255, 250, 230));

    QPainterPath path;

    qreal w = m_width / 2;
    qreal h = m_height / 2;

    switch (m_gateType) {
        case AND:
            path.moveTo(-w, -h);
            path.lineTo(0, -h);
            path.arcTo(QRectF(0, -h, w * 2, m_height), 90, -180);
            path.lineTo(-w, h);
            path.closeSubpath();
            break;

        case OR:
            path.moveTo(-w, -h);
            path.quadTo(0, -h, w, 0);
            path.quadTo(0, h, -w, h);
            path.quadTo(-w / 2, 0, -w, -h);
            break;

        case NOT:
            path.moveTo(-w, -h);
            path.lineTo(w - 5, 0);
            path.lineTo(-w, h);
            path.closeSubpath();

            painter->drawPath(path);
            painter->drawEllipse(QPointF(w - 2, 0), 4, 4);

            painter->drawLine(-w - 10, 0, -w, 0);
            painter->drawLine(w + 2, 0, w + 10, 0);
            return;

        case XOR:
            path.moveTo(-w, -h);
            path.quadTo(0, -h, w, 0);
            path.quadTo(0, h, -w, h);
            path.quadTo(-w / 2, 0, -w, -h);
            painter->drawPath(path);
            painter->drawPath(path.translated(-8, 0));
            return;

        case NAND:
            path.moveTo(-w, -h);
            path.lineTo(0, -h);
            path.arcTo(QRectF(0, -h, w * 2 - 8, m_height), 90, -180);
            path.lineTo(-w, h);
            path.closeSubpath();
            painter->drawPath(path);
            painter->drawEllipse(QPointF(w - 2, 0), 4, 4);
            return;

        case NOR:
            path.moveTo(-w, -h);
            path.quadTo(0, -h, w - 8, 0);
            path.quadTo(0, h, -w, h);
            path.quadTo(-w / 2, 0, -w, -h);
            painter->drawPath(path);
            painter->drawEllipse(QPointF(w - 2, 0), 4, 4);
            return;

        default:
            path.addRect(-w, -h, m_width, m_height);
    }

    painter->drawPath(path);

    painter->setPen(QPen(Qt::black, 1.5));
    for (Pin *pin : m_pins) {
        QPointF relPos = pin->relativePosition();
        QPointF bodyEdge;

        if (relPos.x() < 0) {
            bodyEdge = QPointF(-w, relPos.y());
        } else {
            bodyEdge = QPointF(w, relPos.y());
        }

        painter->drawLine(relPos, bodyEdge);
    }
}

QJsonObject LogicGate::toJson() const
{
    QJsonObject obj = Component::toJson();
    obj["gateType"] = m_gateType;
    return obj;
}

void LogicGate::fromJson(const QJsonObject &json)
{
    Component::fromJson(json);
    m_gateType = static_cast<GateType>(json["gateType"].toInt());
    setupPins();
}