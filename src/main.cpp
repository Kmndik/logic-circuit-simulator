#include <QApplication>
#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QGraphicsPathItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsSceneMouseEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QToolBar>
#include <QAction>
#include <QMenuBar>
#include <QMenu>
#include <QStatusBar>
#include <QDockWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QFormLayout>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QFileDialog>
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QStyleOptionGraphicsItem>
#include <QPixmap>
#include <QTimer>
#include <QPlainTextEdit>
#include <QTransform>
#include <cmath>
#include <vector>
#include <memory>
#include <algorithm>

enum class ComponentType {
    Resistor, Capacitor, Diode, Switch, PulseSource, ACSource, DCSource, Lamp, SevenSegment, Ground
};

enum class WireState {
    Low, High, Undefined
};

class Component : public QGraphicsItem {
public:
    ComponentType type;
    QString name;
    double value;
    int rotationAngle;
    bool isMirrored;
    bool isClosed;
    bool isLit;
    std::vector<QPointF> pins;

    Component(ComponentType t, const QString& n, QGraphicsItem* parent = nullptr)
            : QGraphicsItem(parent), type(t), name(n), value(0.0), rotationAngle(0), isMirrored(false), isClosed(false), isLit(false) {
        setFlags(ItemIsMovable | ItemIsSelectable | ItemSendsGeometryChanges);
        setCacheMode(DeviceCoordinateCache);
        setupPins();
    }

    void setupPins() {
        pins.clear();
        switch (type) {
            case ComponentType::Resistor:
            case ComponentType::Capacitor:
            case ComponentType::Diode:
            case ComponentType::Lamp:
                pins.push_back(QPointF(-20, 0));
                pins.push_back(QPointF(20, 0));
                break;
            case ComponentType::Switch:
                pins.push_back(QPointF(-20, 0));
                pins.push_back(QPointF(20, 0));
                break;
            case ComponentType::PulseSource:
            case ComponentType::ACSource:
            case ComponentType::DCSource:
                pins.push_back(QPointF(0, -20));
                pins.push_back(QPointF(0, 20));
                break;
            case ComponentType::SevenSegment:
                for (int i = 0; i < 8; ++i) pins.push_back(QPointF(-20, -15 + i * 5));
                pins.push_back(QPointF(20, 0));
                break;
            case ComponentType::Ground:
                pins.push_back(QPointF(0, -20));
                break;
        }
    }

    QRectF boundingRect() const override {
        switch (type) {
            case ComponentType::SevenSegment: return QRectF(-25, -25, 50, 60);
            default: return QRectF(-25, -25, 50, 50);
        }
    }

    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override {
        Q_UNUSED(option);
        Q_UNUSED(widget);
        painter->setRenderHint(QPainter::Antialiasing);
        QPen pen(Qt::black, 2);
        if (isSelected()) pen.setColor(Qt::red);
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);

        for (const auto& p : pins) {
            painter->drawEllipse(p, 2, 2);
        }

        switch (type) {
            case ComponentType::Resistor:
                painter->drawRect(-15, -5, 30, 10);
                painter->drawLine(-25, 0, -15, 0);
                painter->drawLine(15, 0, 25, 0);
                break;
            case ComponentType::Capacitor:
                painter->drawLine(-25, 0, -5, 0);
                painter->drawLine(-5, -10, -5, 10);
                painter->drawLine(5, -10, 5, 10);
                painter->drawLine(5, 0, 25, 0);
                break;
            case ComponentType::Diode:
                painter->drawLine(-25, 0, -5, 0);
                painter->drawLine(-5, -10, -5, 10);
                painter->drawLine(-5, -10, 5, 0);
                painter->drawLine(-5, 10, 5, 0);
                painter->drawLine(5, -10, 5, 10);
                painter->drawLine(5, 0, 25, 0);
                break;
            case ComponentType::Switch:
                painter->drawLine(-25, 0, -10, 0);
                painter->drawLine(10, 0, 25, 0);
                painter->drawEllipse(-10, 0, 2, 2);
                painter->drawEllipse(10, 0, 2, 2);
                if (isClosed) painter->drawLine(-10, 0, 10, 0);
                else painter->drawLine(-10, 0, 8, -10);
                break;
            case ComponentType::PulseSource:
            case ComponentType::ACSource:
            case ComponentType::DCSource:
                painter->drawEllipse(QPointF(0, 0), 15, 15);
                painter->drawLine(0, -25, 0, -15);
                painter->drawLine(0, 15, 0, 25);
                if (type == ComponentType::DCSource) {
                    painter->drawText(QRectF(-15, -15, 30, 30), Qt::AlignCenter, "+ -");
                } else if (type == ComponentType::ACSource) {
                    painter->drawArc(QRectF(-8, -8, 16, 16), 0, 180 * 16);
                    painter->drawArc(QRectF(-8, -8, 16, 16), 180 * 16, 180 * 16);
                } else {
                    painter->drawText(QRectF(-15, -15, 30, 30), Qt::AlignCenter, "~");
                }
                break;
            case ComponentType::Lamp:
                painter->drawEllipse(QPointF(0, 0), 12, 12);
                painter->drawLine(-25, 0, -12, 0);
                painter->drawLine(12, 0, 25, 0);
                if (isLit) {
                    painter->setBrush(QColor(255, 255, 0, 150));
                    painter->drawEllipse(QPointF(0, 0), 12, 12);
                }
                break;
            case ComponentType::SevenSegment:
                painter->drawRect(-20, -20, 40, 50);
                painter->drawText(QRectF(-15, -15, 30, 40), Qt::AlignCenter, "8.8");
                break;
            case ComponentType::Ground:
                painter->drawLine(0, -25, 0, 0);
                painter->drawLine(-10, 0, 10, 0);
                painter->drawLine(-7, 5, 7, 5);
                painter->drawLine(-3, 10, 3, 10);
                break;
        }
    }

    QPointF getPinPos(int index) const {
        if (index < 0 || index >= pins.size()) return QPointF();
        return mapToScene(pins[index]);
    }
};

class Wire : public QGraphicsPathItem {
public:
    Component* srcComp;
    int srcPin;
    Component* dstComp;
    int dstPin;
    WireState state;

    Wire(Component* s, int sp, Component* d, int dp, QGraphicsItem* parent = nullptr)
            : QGraphicsPathItem(parent), srcComp(s), srcPin(sp), dstComp(d), dstPin(dp), state(WireState::Undefined) {
        setPen(QPen(Qt::gray, 2));
        setZValue(-1);
    }

    void updatePath() {
        if (!srcComp || !dstComp) return;
        QPointF p1 = srcComp->getPinPos(srcPin);
        QPointF p2 = dstComp->getPinPos(dstPin);
        QPainterPath path;
        path.moveTo(p1);
        QPointF mid = QPointF(p2.x(), p1.y());
        path.lineTo(mid);
        path.lineTo(p2);
        setPath(path);
    }

    void updateColor() {
        switch (state) {
            case WireState::High: setPen(QPen(Qt::red, 2)); break;
            case WireState::Low: setPen(QPen(Qt::blue, 2)); break;
            case WireState::Undefined: setPen(QPen(Qt::gray, 2)); break;
        }
    }
};

class CircuitScene : public QGraphicsScene {
    Q_OBJECT
public:
    Component* currentComponentToPlace;
    Component* wiringSrcComp;
    int wiringSrcPin;
    QGraphicsPathItem* tempWire;
    std::vector<std::unique_ptr<Component>> components;
    std::vector<std::unique_ptr<Wire>> wires;

    CircuitScene(QObject* parent = nullptr) : QGraphicsScene(parent), currentComponentToPlace(nullptr), wiringSrcComp(nullptr), wiringSrcPin(-1), tempWire(nullptr) {
        setSceneRect(-2000, -2000, 4000, 4000);
        setBackgroundBrush(Qt::white);
    }

    void drawBackground(QPainter* painter, const QRectF& rect) override {
        Q_UNUSED(rect);
        painter->setPen(QPen(QColor(240, 240, 240)));
        int gridSize = 20;
        qreal left = rect.left();
        qreal top = rect.top();
        for (qreal x = left; x < rect.right(); x += gridSize) {
            painter->drawLine(QPointF(x, top), QPointF(x, rect.bottom()));
        }
        for (qreal y = top; y < rect.bottom(); y += gridSize) {
            painter->drawLine(QPointF(left, y), QPointF(rect.right(), y));
        }
    }

    void mousePressEvent(QGraphicsSceneMouseEvent* event) override {
        if (event->button() != Qt::LeftButton) {
            QGraphicsScene::mousePressEvent(event);
            return;
        }

        QPointF pos = event->scenePos();
        int gx = std::round(pos.x() / 20.0) * 20;
        int gy = std::round(pos.y() / 20.0) * 20;

        if (currentComponentToPlace) {
            Component* newComp = new Component(currentComponentToPlace->type, currentComponentToPlace->name);
            newComp->setPos(gx, gy);
            addItem(newComp);
            components.emplace_back(newComp);
            currentComponentToPlace = nullptr;
            return;
        }

        QList<QGraphicsItem*> itemsAtPos = items(pos);
        for (QGraphicsItem* item : itemsAtPos) {
            Component* comp = dynamic_cast<Component*>(item);
            if (comp) {
                for (size_t i = 0; i < comp->pins.size(); ++i) {
                    QPointF pinPos = comp->getPinPos(i);
                    if (std::hypot(pinPos.x() - pos.x(), pinPos.y() - pos.y()) <= 10.0) {
                        if (!wiringSrcComp) {
                            wiringSrcComp = comp;
                            wiringSrcPin = i;
                            tempWire = new QGraphicsPathItem();
                            addItem(tempWire);
                        } else {
                            if (wiringSrcComp == comp && wiringSrcPin == i) continue;
                            Wire* newWire = new Wire(wiringSrcComp, wiringSrcPin, comp, i);
                            addItem(newWire);
                            newWire->updatePath();
                            wires.emplace_back(newWire);
                            removeItem(tempWire);
                            delete tempWire;
                            tempWire = nullptr;
                            wiringSrcComp = nullptr;
                            wiringSrcPin = -1;
                            return;
                        }
                    }
                }
            }
        }

        QGraphicsScene::mousePressEvent(event);
    }

    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override {
        if (tempWire && wiringSrcComp) {
            QPointF p1 = wiringSrcComp->getPinPos(wiringSrcPin);
            QPointF p2 = event->scenePos();
            QPainterPath path;
            path.moveTo(p1);
            path.lineTo(QPointF(p2.x(), p1.y()));
            path.lineTo(p2);
            tempWire->setPath(path);
            tempWire->setPen(QPen(Qt::darkGreen, 2, Qt::DashLine));
        }

        for (auto& w : wires) {
            w->updatePath();
        }

        QGraphicsScene::mouseMoveEvent(event);
    }

    void keyPressEvent(QKeyEvent* keyEvent) override {
        if (keyEvent->key() == Qt::Key_R) {
            for (QGraphicsItem* item : selectedItems()) {
                Component* comp = dynamic_cast<Component*>(item);
                if (comp) {
                    comp->setRotation(comp->rotation() + 90);
                    comp->update();
                }
            }
        } else if (keyEvent->key() == Qt::Key_M) {
            for (QGraphicsItem* item : selectedItems()) {
                Component* comp = dynamic_cast<Component*>(item);
                if (comp) {
                    comp->isMirrored = !comp->isMirrored;
                    comp->setTransform(QTransform::fromScale(comp->isMirrored ? -1 : 1, 1));
                    comp->update();
                }
            }
        } else if (keyEvent->key() == Qt::Key_Delete) {
            while (!selectedItems().isEmpty()) {
                QGraphicsItem* item = selectedItems().first();
                Component* comp = dynamic_cast<Component*>(item);
                if (comp) {
                    auto it = std::remove_if(components.begin(), components.end(),
                                             [&comp](const std::unique_ptr<Component>& c) { return c.get() == comp; });
                    if (it != components.end()) components.erase(it, components.end());
                } else {
                    Wire* wire = dynamic_cast<Wire*>(item);
                    if (wire) {
                        auto it = std::remove_if(wires.begin(), wires.end(),
                                                 [&wire](const std::unique_ptr<Wire>& w) { return w.get() == wire; });
                        if (it != wires.end()) wires.erase(it, wires.end());
                    }
                }
                delete item;
            }
        } else {
            QGraphicsScene::keyPressEvent(keyEvent);
        }
    }
};

class CircuitView : public QGraphicsView {
    Q_OBJECT
public:
    CircuitView(CircuitScene* scene, QWidget* parent = nullptr) : QGraphicsView(scene, parent) {
        setRenderHint(QPainter::Antialiasing);
        setDragMode(QGraphicsView::RubberBandDrag);
        setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    }

    void wheelEvent(QWheelEvent* event) override {
        if (event->modifiers() & Qt::ControlModifier) {
            const qreal factor = 1.1;
            if (event->angleDelta().y() > 0) scale(factor, factor);
            else scale(1.0 / factor, 1.0 / factor);
        } else {
            QGraphicsView::wheelEvent(event);
        }
    }

    void mouseMoveEvent(QMouseEvent* event) override {
        QPointF scenePos = mapToScene(event->pos());
        emit mouseMoved(QString("X: %1, Y: %2").arg(std::round(scenePos.x())).arg(std::round(scenePos.y())));
        QGraphicsView::mouseMoveEvent(event);
    }

    signals:
            void mouseMoved(const QString& pos);
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    CircuitScene* scene;
    CircuitView* view;
    QTreeWidget* libraryTree;
    QPlainTextEdit* logWindow;
    QLabel* statusLabel;
    QAction* runAction;
    QAction* pauseAction;
    QAction* stopAction;
    QTimer* simTimer;
    bool isSimRunning;

    MainWindow(QWidget* parent = nullptr) : QMainWindow(parent), isSimRunning(false) {
        setupUi();
        setupConnections();
        simTimer = new QTimer(this);
        connect(simTimer, &QTimer::timeout, this, &MainWindow::runSimulationStep);
    }

    void setupUi() {
        setWindowTitle("Proteus Simulator - Qt 6.5.3");
        resize(1200, 800);

        scene = new CircuitScene(this);
        view = new CircuitView(scene, this);
        setCentralWidget(view);

        QDockWidget* libDock = new QDockWidget("Component Library", this);
        libraryTree = new QTreeWidget(libDock);
        libraryTree->setHeaderHidden(true);
        libDock->setWidget(libraryTree);
        addDockWidget(Qt::LeftDockWidgetArea, libDock);

        populateLibrary();

        QDockWidget* propDock = new QDockWidget("Properties", this);
        QWidget* propWidget = new QWidget(propDock);
        QFormLayout* propLayout = new QFormLayout(propWidget);
        QLineEdit* nameEdit = new QLineEdit(propWidget);
        QLineEdit* valueEdit = new QLineEdit(propWidget);
        propLayout->addRow("Name:", nameEdit);
        propLayout->addRow("Value:", valueEdit);
        propDock->setWidget(propWidget);
        addDockWidget(Qt::RightDockWidgetArea, propDock);

        QDockWidget* logDock = new QDockWidget("Simulation Log", this);
        logWindow = new QPlainTextEdit(logDock);
        logWindow->setReadOnly(true);
        logDock->setWidget(logWindow);
        addDockWidget(Qt::BottomDockWidgetArea, logDock);

        QToolBar* toolbar = addToolBar("Main Toolbar");
        runAction = toolbar->addAction("Run");
        pauseAction = toolbar->addAction("Pause");
        stopAction = toolbar->addAction("Stop");
        toolbar->addSeparator();
        QAction* saveAction = toolbar->addAction("Save");
        QAction* loadAction = toolbar->addAction("Load");
        QAction* exportAction = toolbar->addAction("Export Image");

        QMenu* fileMenu = menuBar()->addMenu("File");
        fileMenu->addAction(saveAction);
        fileMenu->addAction(loadAction);
        fileMenu->addAction(exportAction);
        fileMenu->addSeparator();
        fileMenu->addAction("Exit", this, &QWidget::close);

        QMenu* editMenu = menuBar()->addMenu("Edit");
        editMenu->addAction("Rotate (R)");
        editMenu->addAction("Mirror (M)");
        editMenu->addAction("Delete (Del)");

        statusLabel = new QLabel("X: 0, Y: 0", this);
        statusBar()->addWidget(statusLabel);
    }

    void populateLibrary() {
        QTreeWidgetItem* sources = new QTreeWidgetItem(libraryTree, QStringList() << "Sources");
        new QTreeWidgetItem(sources, QStringList() << "DC Source");
        new QTreeWidgetItem(sources, QStringList() << "AC Source");
        new QTreeWidgetItem(sources, QStringList() << "Pulse Source");
        new QTreeWidgetItem(sources, QStringList() << "Ground");

        QTreeWidgetItem* passive = new QTreeWidgetItem(libraryTree, QStringList() << "Passive");
        new QTreeWidgetItem(passive, QStringList() << "Resistor");
        new QTreeWidgetItem(passive, QStringList() << "Capacitor");
        new QTreeWidgetItem(passive, QStringList() << "Diode");

        QTreeWidgetItem* active = new QTreeWidgetItem(libraryTree, QStringList() << "Active/Output");
        new QTreeWidgetItem(active, QStringList() << "Switch");
        new QTreeWidgetItem(active, QStringList() << "Lamp");
        new QTreeWidgetItem(active, QStringList() << "7-Segment Display");

        libraryTree->expandAll();
    }

    void setupConnections() {
        connect(libraryTree, &QTreeWidget::itemClicked, this, &MainWindow::onLibraryItemClicked);
        connect(view, &CircuitView::mouseMoved, this, &MainWindow::onMouseMoved);
        connect(runAction, &QAction::triggered, this, &MainWindow::onRun);
        connect(pauseAction, &QAction::triggered, this, &MainWindow::onPause);
        connect(stopAction, &QAction::triggered, this, &MainWindow::onStop);
    }

    void onLibraryItemClicked(QTreeWidgetItem* item, int column) {
        Q_UNUSED(column);
        if (!item->parent()) return;
        QString text = item->text(0);
        ComponentType type;
        if (text == "DC Source") type = ComponentType::DCSource;
        else if (text == "AC Source") type = ComponentType::ACSource;
        else if (text == "Pulse Source") type = ComponentType::PulseSource;
        else if (text == "Ground") type = ComponentType::Ground;
        else if (text == "Resistor") type = ComponentType::Resistor;
        else if (text == "Capacitor") type = ComponentType::Capacitor;
        else if (text == "Diode") type = ComponentType::Diode;
        else if (text == "Switch") type = ComponentType::Switch;
        else if (text == "Lamp") type = ComponentType::Lamp;
        else if (text == "7-Segment Display") type = ComponentType::SevenSegment;
        else return;

        scene->currentComponentToPlace = new Component(type, text);
        logWindow->appendPlainText("Selected: " + text + ". Click on grid to place.");
    }

    void onMouseMoved(const QString& pos) {
        statusLabel->setText(pos);
    }

    void onRun() {
        if (!isSimRunning) {
            isSimRunning = true;
            simTimer->start(100);
            logWindow->appendPlainText("Simulation started.");
        }
    }

    void onPause() {
        if (isSimRunning) {
            simTimer->stop();
            isSimRunning = false;
            logWindow->appendPlainText("Simulation paused.");
        }
    }

    void onStop() {
        simTimer->stop();
        isSimRunning = false;
        for (auto& w : scene->wires) {
            w->state = WireState::Undefined;
            w->updateColor();
        }
        for (auto& c : scene->components) {
            if (c->type == ComponentType::Lamp) c->isLit = false;
            c->update();
        }
        logWindow->appendPlainText("Simulation stopped. State reset.");
    }

    void runSimulationStep() {
        for (auto& w : scene->wires) {
            w->state = WireState::Low;
        }

        Component* ground = nullptr;
        Component* dcSource = nullptr;
        for (auto& c : scene->components) {
            if (c->type == ComponentType::Ground) ground = c.get();
            if (c->type == ComponentType::DCSource) dcSource = c.get();
        }

        if (!ground) {
            logWindow->appendPlainText("DRC Error: Floating pins detected (No Ground).");
        }

        if (dcSource && ground) {
            bool pathToGround = false;
            Component* current = dcSource;
            for (int i = 0; i < 2; ++i) {
                for (auto& w : scene->wires) {
                    if (w->srcComp == current && w->srcPin == i) {
                        Component* next = w->dstComp;
                        if (next == ground) {
                            pathToGround = true;
                            w->state = WireState::High;
                            break;
                        }
                        if (next->type == ComponentType::Switch) {
                            if (next->isClosed) {
                                w->state = WireState::High;
                                current = next;
                                i = -1;
                                break;
                            }
                        }
                        if (next->type == ComponentType::Lamp) {
                            w->state = WireState::High;
                            next->isLit = true;
                            next->update();
                            current = next;
                            i = -1;
                            break;
                        }
                    }
                }
            }
            if (!pathToGround && dcSource) {
                logWindow->appendPlainText("DRC Warning: DC Source not connected to ground properly.");
            }
        }

        for (auto& w : scene->wires) {
            w->updateColor();
        }
    }
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}

#include "main.moc"