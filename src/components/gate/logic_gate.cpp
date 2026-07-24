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

