#include "logic_gate.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

LogicGate::LogicGate(GateType type, QGraphicsItem *parent)
        : Component(parent)
        , m_gateType(type)
{
    m_type = LogicGate;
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
        if (pin->type() == PinType::INPUT)
            inputs.append(pin->state());
    }

    for (LogicState s : inputs) {
        if (s == LogicState::UNDEFINED)
            return LogicState::UNDEFINED;
    }

    bool result = false;

    switch (m_gateType) {
        case AND:
            result = (inputs[0] == LogicState::HIGH) &&
                     (inputs[1] == LogicState::HIGH);
            break;

        case OR:
            result = (inputs[0] == LogicState::HIGH) ||
                     (inputs[1] == LogicState::HIGH);
            break;

        case NOT:
            result = (inputs[0] == LogicState::LOW);
            break;

        case XOR:
            result = (inputs[0] != inputs[1]) &&
                     (inputs[0] != LogicState::UNDEFINED);
            break;

        case NAND:
            result = !((inputs[0] == LogicState::HIGH) &&
                       (inputs[1] == LogicState::HIGH));
            break;

        case NOR:
            result = !((inputs[0] == LogicState::HIGH) ||
                       (inputs[1] == LogicState::HIGH));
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
        if (pin->type() == PinType::OUTPUT)
            pin->setState(output);
    }
}

void LogicGate::drawComponent(QPainter *painter) {
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QColor(255, 250, 230));

    QPainterPath path;

    qreal w = m_width / 2;
    qreal h = m_height / 2;

    switch (m_gateType) {
    }
    painter->drawPath(path);

    painter->setPen(QPen(Qt::black,1.5));

    for (Pin *pin : m_pins) {

        QPointF relPos = pin->relativePosition();

        QPointF bodyEdge;

        if(relPos.x()<0)
            bodyEdge = QPointF(-w, relPos.y());
        else
            bodyEdge = QPointF(w, relPos.y());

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