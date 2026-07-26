#include "and_gate.h"

AndGate::AndGate(QGraphicsItem *parent)
        : LogicGate(AND, parent)
{
    setName("AND");
}