#include "canvas.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QDebug>

#include <QDataStream>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include "components/component.h"
#include "components/gate/logic_gate.h"
#include "components/gate/and_gate.h"

#include <QSet>
#include <QGraphicsPathItem>
#include "components/pin.h"
#include "components/wire.h"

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

    if (m_activeWirePin)
        updateWirePreview(scenePos);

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
        (event->button() == Qt::LeftButton && m_spacePressed)) {
        m_isDragging = true;
        m_lastMousePos = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    if (event->button() == Qt::LeftButton) {
        QPointF scenePos = mapToScene(event->pos());

        if (m_placingMode) {
            if (m_snapToGrid) scenePos = snapToGridPoint(scenePos);
            emit componentPlaced(scenePos);
            event->accept();
            return;
        }

        QGraphicsItem *hit = scene()->itemAt(scenePos, transform());
        Pin *pin = qobject_cast<Pin*>(reinterpret_cast<QObject *>(hit));

        if (pin) {
            if (!m_activeWirePin)
                startWireFromPin(pin);
            else
                finishWireAtPin(pin);
            event->accept();
            return;
        }

        if (m_activeWirePin) {
            cancelWire();
            event->accept();
            return;
        }
    }

    if (event->button() == Qt::RightButton && m_activeWirePin) {
        cancelWire();
        event->accept();
        return;
    }

    QGraphicsView::mousePressEvent(event);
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
            deleteSelectedItems();
            break;

        case Qt::Key_Escape:
            if (m_activeWirePin)
                cancelWire();
            else if (m_placingMode)
                    emit placingCancelled();
            break;

        case Qt::Key_R:
            for (QGraphicsItem *item : scene()->selectedItems()) {
                Component *comp = qgraphicsitem_cast<Component*>(item);
                if (comp && !qgraphicsitem_cast<Wire*>(comp))
                    comp->rotate(90);
            }
            break;

        default:
            QGraphicsView::keyPressEvent(event);
    }
}

void Canvas::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space) {
        m_spacePressed = false;
    }
    QGraphicsView::keyReleaseEvent(event);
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
void Canvas::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-component"))
        event->acceptProposedAction();
    else
        event->ignore();
}

void Canvas::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-component"))
        event->acceptProposedAction();
    else
        event->ignore();
}

void Canvas::dropEvent(QDropEvent *event)
{
    if (!event->mimeData()->hasFormat("application/x-component")) {
        event->ignore();
        return;
    }

    QPointF scenePos = mapToScene(event->position().toPoint());
    if (m_snapToGrid)
        scenePos = snapToGridPoint(scenePos);

    Component *comp = createComponentFromMimeData(event->mimeData(), scenePos);
    if (comp) {
        scene()->addItem(comp);
        comp->setPos(scenePos);
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

Component* Canvas::createComponentFromMimeData(const QMimeData *data, const QPointF &)
{
    QByteArray encoded = data->data("application/x-component");
    QDataStream stream(&encoded, QIODevice::ReadOnly);
    QString type;
    stream >> type;

    LogicGate::GateType gateType;
    QString name;

    if      (type == "AndGate")  { gateType = LogicGate::AND;  name = "AND"; }
    else if (type == "OrGate")   { gateType = LogicGate::OR;   name = "OR"; }
    else if (type == "NotGate")  { gateType = LogicGate::NOT;  name = "NOT"; }
    else if (type == "XorGate")  { gateType = LogicGate::XOR;  name = "XOR"; }
    else if (type == "NandGate") { gateType = LogicGate::NAND; name = "NAND"; }
    else if (type == "NorGate")  { gateType = LogicGate::NOR;  name = "NOR"; }
    else return nullptr;

    LogicGate *gate = new LogicGate(gateType);
    gate->setName(name);
    return gate;
}

void Canvas::setPlacingMode(bool placing)
{
    m_placingMode = placing;
    if (placing) cancelWire();
}

void Canvas::startWireFromPin(Pin *pin)
{
    m_activeWirePin = pin;

    m_previewItem = new QGraphicsPathItem();
    m_previewItem->setPen(QPen(QColor(0, 120, 215), 2, Qt::DashLine));
    m_previewItem->setZValue(5);
    scene()->addItem(m_previewItem);

    emit statusMessage("Wiring: click another pin (Esc to cancel)");
}

void Canvas::finishWireAtPin(Pin *pin)
{
    if (pin == m_activeWirePin) { cancelWire(); return; }

    Pin *out = nullptr;
    Pin *in  = nullptr;

    if (m_activeWirePin->pinType() == PinType::OUTPUT && pin->pinType() == PinType::INPUT) {
        out = m_activeWirePin; in = pin;
    } else if (m_activeWirePin->pinType() == PinType::INPUT && pin->pinType() == PinType::OUTPUT) {
        out = pin; in = m_activeWirePin;
    } else {
        emit statusMessage("Invalid connection: wire must go OUTPUT -> INPUT");
        cancelWire();
        return;
    }

    Wire *wire = new Wire();
    scene()->addItem(wire);
    wire->setStartPin(out);
    wire->setEndPin(in);
    wire->buildOrthogonalPath();

    cancelWire();
    emit statusMessage("Wire connected");
}

void Canvas::cancelWire()
{
    m_activeWirePin = nullptr;
    if (m_previewItem) {
        scene()->removeItem(m_previewItem);
        delete m_previewItem;
        m_previewItem = nullptr;
    }
}

void Canvas::updateWirePreview(const QPointF &mouseScenePos)
{
    if (!m_previewItem || !m_activeWirePin) return;

    QPointF s = m_activeWirePin->scenePos();
    QPointF e = mouseScenePos;
    if (m_snapToGrid) e = snapToGridPoint(e);

    QPainterPath path;
    path.moveTo(s);
    if (qAbs(s.x() - e.x()) > 1 && qAbs(s.y() - e.y()) > 1)
        path.lineTo(e.x(), s.y());
    path.lineTo(e);

    m_previewItem->setPath(path);
}

void Canvas::deleteSelectedItems()
{
    cancelWire();

    QList<QGraphicsItem*> toDelete = scene()->selectedItems();

    for (QGraphicsItem *item : scene()->selectedItems()) {
        Component *comp = qgraphicsitem_cast<Component*>(item);
        if (!comp) continue;
        for (Pin *pin : comp->pins())
            for (Wire *w : pin->connectedWires())
                if (!toDelete.contains(w))
                    toDelete.append(w);
    }

    QSet<QGraphicsItem*> deletedItems;

    for (QGraphicsItem *item : toDelete) {
        Wire *w = qgraphicsitem_cast<Wire*>(item);
        if (w) {
            w->setStartPin(nullptr);
            w->setEndPin(nullptr);
            scene()->removeItem(w);
            delete w;
            deletedItems.insert(item);
        }
    }

    for (QGraphicsItem *item : toDelete) {
        if (deletedItems.contains(item)) continue;
        Component *comp = qgraphicsitem_cast<Component*>(item);
        if (comp) {
            scene()->removeItem(comp);
            delete comp;
        }
    }
}