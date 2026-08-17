#ifndef CANVAS_H
#define CANVAS_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPointF>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QScrollBar>
#include <QPainter>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QGraphicsPathItem>

class Component;
class Pin;

class Canvas : public QGraphicsView
{
Q_OBJECT

public:
    explicit Canvas(QGraphicsScene *scene, QWidget *parent = nullptr);

    void setGridSize(int size);
    int gridSize() const;

    void setSnapToGrid(bool snap);
    bool snapToGrid() const;

    void showGridLines(bool show);

    void zoomIn();
    void zoomOut();
    void resetZoom();

    void undo();
    void redo();

    QPointF snapToGridPoint(const QPointF &point) const;

    void setPlacingMode(bool placing);

signals:
    void mousePositionChanged(const QPointF &pos);
    void zoomChanged(qreal zoom);
    void componentPlaced(const QPointF &pos);

    void placingCancelled();
    void statusMessage(const QString &msg);

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;

    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;

    void mousePressEvent(QMouseEvent *event) override;
private:
    void updateZoom();

    Component* createComponentFromMimeData(const QMimeData *data, const QPointF &pos);

    int m_gridSize;
    bool m_snapToGrid;
    bool m_showGrid;
    qreal m_zoom;
    bool m_isDragging;
    bool m_spacePressed = false;
    QPoint m_lastMousePos;

    void startWireFromPin(Pin *pin);
    void finishWireAtPin(Pin *pin);
    void cancelWire();
    void deleteSelectedItems();
    void updateWirePreview(const QPointF &mouseScenePos);

    bool m_placingMode = false;
    Pin *m_activeWirePin = nullptr;
    QGraphicsPathItem *m_previewItem = nullptr;
};

#endif