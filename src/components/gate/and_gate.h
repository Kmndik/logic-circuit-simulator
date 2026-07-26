#ifndef AND_GATE_H
#define AND_GATE_H

#include "logic_gate.h"

class AndGate : public LogicGate
{
public:
    explicit AndGate(QGraphicsItem *parent = nullptr);

    static QString className() { return "AND Gate"; }
    static QString category() { return "Logic Gates"; }
};

#endif