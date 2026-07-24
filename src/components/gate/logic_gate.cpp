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

