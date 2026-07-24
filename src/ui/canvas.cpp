#include "canvas.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QDebug>

Canvas::Canvas(QGraphicsScene *scene, QWidget *parent)
        : QGraphicsView(scene, parent)
        , m_gridSize(20)
        , m_snapToGrid(true)
        , m_showGrid(true)
        , m_zoom(1.0)
        , m_isDragging(false)
{
    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);

    setBackgroundBrush(QColor(240, 240, 240));

    setDragMode(QGraphicsView::RubberBandDrag);

    setAcceptDrops(true);
}

void Canvas::setGridSize(int size)
{
    m_gridSize = size;
    viewport()->update();
}

int Canvas::gridSize() const
{
    return m_gridSize;
}

void Canvas::setSnapToGrid(bool snap)
{
    m_snapToGrid = snap;
}

bool Canvas::snapToGrid() const
{
    return m_snapToGrid;
}

void Canvas::showGridLines(bool show)
{
    m_showGrid = show;
    viewport()->update();
}

void Canvas::zoomIn()
{
    scale(1.2, 1.2);
    m_zoom *= 1.2;
    updateZoom();
}

void Canvas::zoomOut()
{
    scale(1.0 / 1.2, 1.0 / 1.2);
    m_zoom /= 1.2;
    updateZoom();
}

void Canvas::resetZoom()
{
    resetTransform();
    m_zoom = 1.0;
    updateZoom();
}

void Canvas::undo()
{
    // TODO: Implement undo
    qDebug() << "Undo called";
}

void Canvas::redo()
{
    // TODO: Implement redo
    qDebug() << "Redo called";
}

QPointF Canvas::snapToGridPoint(const QPointF &point) const
{
    if (!m_snapToGrid)
        return point;

    qreal x = qRound(point.x() / m_gridSize) * m_gridSize;
    qreal y = qRound(point.y() / m_gridSize) * m_gridSize;

    return QPointF(x, y);
}

void Canvas::updateZoom()
{
    emit zoomChanged(m_zoom);
}

void Canvas::wheelEvent(QWheelEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        if (event->angleDelta().y() > 0) {
            zoomIn();
        } else {
            zoomOut();
        }
    } else {
        QGraphicsView::wheelEvent(event);
    }
}

void Canvas::mouseMoveEvent(QMouseEvent *event)
{
    QPointF scenePos = mapToScene(event->pos());
    emit mousePositionChanged(scenePos);

    if (m_isDragging) {
        QPointF delta = mapToScene(event->pos()) - mapToScene(m_lastMousePos);
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        m_lastMousePos = event->pos();
    }

    QGraphicsView::mouseMoveEvent(event);
}

void Canvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton ||
        (event->button() == Qt::LeftButton && event->modifiers() & Qt::SpaceBar)) {
        m_isDragging = true;
        m_lastMousePos = event->pos();
        setCursor(Qt::ClosedHandCursor);
    } else {
        QGraphicsView::mousePressEvent(event);
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton || m_isDragging) {
        m_isDragging = false;
        setCursor(Qt::ArrowCursor);
    }

    QGraphicsView::mouseReleaseEvent(event);
}

void Canvas::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
        case Qt::Key_Delete:
            // TODO: Delete selected items
            break;
        case Qt::Key_Z:
            if (event->modifiers() & Qt::ControlModifier) {
                if (event->modifiers() & Qt::ShiftModifier) {
                    redo();
                } else {
                    undo();
                }
            }
            break;
        default:
            QGraphicsView::keyPressEvent(event);
    }
}

void Canvas::drawBackground(QPainter *painter, const QRectF &rect)
{
    QGraphicsView::drawBackground(painter, rect);

    if (!m_showGrid)
        return;

    painter->save();

    QPen gridPen(QColor(200, 200, 200), 1);
    painter->setPen(gridPen);

    int left = static_cast<int>(rect.left());
    int top = static_cast<int>(rect.top());
    int right = static_cast<int>(rect.right());
    int bottom = static_cast<int>(rect.bottom());

    left = left - (left % m_gridSize);
    top = top - (top % m_gridSize);

    for (int x = left; x <= right; x += m_gridSize) {
        painter->drawLine(x, top, x, bottom);
    }

    for (int y = top; y <= bottom; y += m_gridSize) {
        painter->drawLine(left, y, right, y);
    }

    painter->restore();
}