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

signals:
    void mousePositionChanged(const QPointF &pos);
    void zoomChanged(qreal zoom);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;

    void wheelEvent(QWheelEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;

private:
    void updateZoom();

    int m_gridSize;
    bool m_snapToGrid;
    bool m_showGrid;
    qreal m_zoom;
    bool m_isDragging;
    bool m_spacePressed = false;
    QPoint m_lastMousePos;
};

#endif