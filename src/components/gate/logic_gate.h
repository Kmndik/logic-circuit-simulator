#ifndef LOGIC_GATE_H
#define LOGIC_GATE_H

#include "../component.h"

class LogicGate : public Component
{
public:
    enum GateType {
        AND,
        OR,
        NOT,
        XOR,
        NAND,
        NOR,
        XNOR
    };

    explicit LogicGate(GateType type, QGraphicsItem *parent = nullptr);

    GateType gateType() const { return m_gateType; }

    void updateLogic() override;
    QJsonObject toJson() const override;
    void fromJson(const QJsonObject &json) override;

protected:
    void drawComponent(QPainter *painter) override;
    void setupPins() override;

    virtual LogicState computeOutput();

    GateType m_gateType;
};

#endif