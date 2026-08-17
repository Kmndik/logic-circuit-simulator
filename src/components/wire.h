#ifndef WIRE_H
#define WIRE_H

#include "component.h"
#include <QVector>

class Wire : public Component
{
public:
    explicit Wire(QGraphicsItem *parent = nullptr);

    void setStartPin(Pin *pin);
    void setEndPin(Pin *pin);

    Pin* startPin() const { return m_startPin; }
    Pin* endPin() const { return m_endPin; }

    void addPoint(const QPointF &point);
    void clearPoints();
    QVector<QPointF> points() const { return m_points; }

    void updateLogic() override;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;

    void buildOrthogonalPath();
    void refresh();

protected:
    void drawComponent(QPainter *painter) override;
    void setupPins() override {}

private:
    Pin *m_startPin;
    Pin *m_endPin;
    QVector<QPointF> m_points;
};

#endif