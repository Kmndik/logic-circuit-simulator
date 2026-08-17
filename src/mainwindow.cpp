#include "mainwindow.h"
#include "ui/canvas.h"
#include <QApplication>
#include <QMessageBox>
#include <QFileDialog>
#include <QCloseEvent>
#include "ui/componentlistwidget.h"
#include "components/gate/logic_gate.h"

MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent)
        , showGrid(true)
        , gridSize(20)
        , snapToGrid(true)
        , currentZoom(1.0)
        , m_isPlacingComponent(false)
{
    setWindowTitle("Logic Circuit Simulator");
    setMinimumSize(1200, 800);

    setupUI();
    createMenus();
    createToolBar();
    createStatusBar();
    createComponentLibrary();
    createPropertiesPanel();
    connectSignals();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    scene = new QGraphicsScene(this);
    scene->setSceneRect(-5000, -5000, 10000, 10000);

    canvas = new Canvas(scene, this);
    canvas->setGridSize(gridSize);
    canvas->setSnapToGrid(snapToGrid);
    canvas->showGridLines(showGrid);
    setCentralWidget(canvas);
}

void MainWindow::createMenus()
{
    fileMenu = menuBar()->addMenu("&File");

    QAction *newAction = fileMenu->addAction("&New Project");
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::onNewProject);

    QAction *openAction = fileMenu->addAction("&Open Project");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpenProject);

    QAction *saveAction = fileMenu->addAction("&Save Project");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveProject);

    QAction *saveAsAction = fileMenu->addAction("Save &As");
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::onSaveAsProject);

    fileMenu->addSeparator();

    QAction *exitAction = fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &MainWindow::onExit);

    editMenu = menuBar()->addMenu("&Edit");

    QAction *undoAction = editMenu->addAction("&Undo");
    undoAction->setShortcut(QKeySequence::Undo);
    connect(undoAction, &QAction::triggered, this, &MainWindow::onUndo);

    QAction *redoAction = editMenu->addAction("&Redo");
    redoAction->setShortcut(QKeySequence::Redo);
    connect(redoAction, &QAction::triggered, this, &MainWindow::onRedo);

    editMenu->addSeparator();
    editMenu->addAction("Cu&t");
    editMenu->addAction("&Copy");
    editMenu->addAction("&Paste");
    editMenu->addAction("&Delete");

    viewMenu = menuBar()->addMenu("&View");

    QAction *zoomInAction = viewMenu->addAction("Zoom &In");
    zoomInAction->setShortcut(QKeySequence::ZoomIn);
    connect(zoomInAction, &QAction::triggered, this, &MainWindow::onZoomIn);

    QAction *zoomOutAction = viewMenu->addAction("Zoom &Out");
    zoomOutAction->setShortcut(QKeySequence::ZoomOut);
    connect(zoomOutAction, &QAction::triggered, this, &MainWindow::onZoomOut);

    QAction *zoomResetAction = viewMenu->addAction("&Reset Zoom");
    zoomResetAction->setShortcut(Qt::CTRL | Qt::Key_0);
    connect(zoomResetAction, &QAction::triggered, this, &MainWindow::onZoomReset);

    viewMenu->addSeparator();

    QAction *gridAction = viewMenu->addAction("Show &Grid");
    gridAction->setCheckable(true);
    gridAction->setChecked(showGrid);
    gridAction->setShortcut(Qt::Key_G);
    connect(gridAction, &QAction::toggled, this, &MainWindow::toggleGrid);

    QAction *snapAction = viewMenu->addAction("Snap to &Grid");
    snapAction->setCheckable(true);
    snapAction->setChecked(snapToGrid);
    snapAction->setShortcut(Qt::Key_S);
    connect(snapAction, &QAction::toggled, this, &MainWindow::toggleSnapToGrid);

    simulateMenu = menuBar()->addMenu("&Simulate");
    simulateMenu->addAction("&Run");
    simulateMenu->addAction("&Pause");
    simulateMenu->addAction("&Stop");
}

void MainWindow::createToolBar()
{
    mainToolBar = addToolBar("Main Toolbar");
    mainToolBar->setMovable(true);
    mainToolBar->setIconSize(QSize(24, 24));

    mainToolBar->addAction(QIcon(":/icons/new.png"), "New");
    mainToolBar->addAction(QIcon(":/icons/open.png"), "Open");
    mainToolBar->addAction(QIcon(":/icons/save.png"), "Save");
    mainToolBar->addSeparator();

    mainToolBar->addAction(QIcon(":/icons/undo.png"), "Undo");
    mainToolBar->addAction(QIcon(":/icons/redo.png"), "Redo");
    mainToolBar->addSeparator();

    mainToolBar->addAction(QIcon(":/icons/zoom-in.png"), "Zoom In");
    mainToolBar->addAction(QIcon(":/icons/zoom-out.png"), "Zoom Out");
    mainToolBar->addAction(QIcon(":/icons/zoom-fit.png"), "Fit");
}

void MainWindow::createStatusBar()
{
    statusBar = new QStatusBar(this);
    setStatusBar(statusBar);

    positionLabel = new QLabel("Position: (0, 0)");
    statusBar->addWidget(positionLabel);

    statusBar->addPermanentWidget(new QLabel("|"));

    zoomLabel = new QLabel("Zoom: 100%");
    statusBar->addPermanentWidget(zoomLabel);

    statusBar->addPermanentWidget(new QLabel("|"));

    QLabel *gridInfo = new QLabel("Grid: 20px");
    statusBar->addPermanentWidget(gridInfo);
}

void MainWindow::createComponentLibrary()
{
    componentDock = new QDockWidget("Component Library", this);
    componentDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);

    componentList = new ComponentListWidget(componentDock);
    componentList->setViewMode(QListWidget::IconMode);
    componentList->setIconSize(QSize(48, 48));
    componentList->setGridSize(QSize(110, 70));
    componentList->setSpacing(8);
    componentList->setMovement(QListWidget::Static);

    struct ComponentEntry { QString displayName; QString internalType; };
    const QList<ComponentEntry> entries = {
            {"AND",  "AndGate"},
            {"OR",   "OrGate"},
            {"NOT",  "NotGate"},
            {"XOR",  "XorGate"},
            {"NAND", "NandGate"},
            {"NOR",  "NorGate"},
    };

    for (const ComponentEntry &entry : entries) {
        QListWidgetItem *item = new QListWidgetItem(entry.displayName);
        item->setData(Qt::UserRole, entry.internalType);   // <-- خط حیاتی
        componentList->addItem(item);
    }

    componentDock->setWidget(componentList);
    addDockWidget(Qt::LeftDockWidgetArea, componentDock);
}

void MainWindow::createPropertiesPanel()
{
    propertiesDock = new QDockWidget("Properties", this);
    propertiesDock->setAllowedAreas(Qt::RightDockWidgetArea);

    QWidget *propertiesWidget = new QWidget();
    // TODO: Add property editors here

    propertiesDock->setWidget(propertiesWidget);
    addDockWidget(Qt::RightDockWidgetArea, propertiesDock);
}

void MainWindow::connectSignals()
{
    connect(canvas, &Canvas::mousePositionChanged, this, &MainWindow::updatePositionLabel);
    connect(canvas, &Canvas::zoomChanged, this, &MainWindow::updateZoomLabel);
    connect(componentList, &ComponentListWidget::componentSelected,
            this, &MainWindow::onComponentSelected);
    connect(canvas, &Canvas::componentPlaced, this, &MainWindow::onCanvasClicked);

    connect(canvas, &Canvas::statusMessage, this, [this](const QString &msg) {
        statusBar->showMessage(msg, 3000);
    });

    connect(canvas, &Canvas::placingCancelled, this, [this] {
        m_isPlacingComponent = false;
        m_selectedComponentType.clear();
        canvas->setPlacingMode(false);
        canvas->setCursor(Qt::ArrowCursor);
    });
}

void MainWindow::onCanvasClicked(const QPointF &pos)
{
    if (!m_isPlacingComponent || m_selectedComponentType.isEmpty()) {
        return;
    }

    Component *comp = createComponentFromType(m_selectedComponentType);

    if (comp) {
        comp->setPos(pos);
        scene->addItem(comp);

        m_isPlacingComponent = false;
        m_selectedComponentType.clear();
        canvas->setCursor(Qt::ArrowCursor);
        statusBar->showMessage("Component placed", 2000);
    }

    canvas->setPlacingMode(false);
}

Component* MainWindow::createComponentFromType(const QString &type)
{
    Component *comp = nullptr;

    if (type == "AndGate") {
        comp = new LogicGate(LogicGate::AND);
        comp->setName("AND");
    } else if (type == "OrGate") {
        comp = new LogicGate(LogicGate::OR);
        comp->setName("OR");
    } else if (type == "NotGate") {
        comp = new LogicGate(LogicGate::NOT);
        comp->setName("NOT");
    } else if (type == "XorGate") {
        comp = new LogicGate(LogicGate::XOR);
        comp->setName("XOR");
    } else if (type == "NandGate") {
        comp = new LogicGate(LogicGate::NAND);
        comp->setName("NAND");
    } else if (type == "NorGate") {
        comp = new LogicGate(LogicGate::NOR);
        comp->setName("NOR");
    }

    return comp;
}

void MainWindow::onComponentSelected(const QString &componentType)
{
    m_selectedComponentType = componentType;
    m_isPlacingComponent = true;

    canvas->setCursor(Qt::CrossCursor);

    statusBar->showMessage(QString("Click on canvas to place %1").arg(componentType), 3000);

    canvas->setPlacingMode(true);
}

void MainWindow::onNewProject()
{
    QMessageBox::StandardButton reply = QMessageBox::question(
            this, "New Project",
            "Create a new project? Unsaved changes will be lost.",
            QMessageBox::Yes | QMessageBox::No
    );

    if (reply == QMessageBox::Yes) {
        scene->clear();
        setWindowTitle("Logic Circuit Simulator - Untitled");
    }
}

void MainWindow::onOpenProject()
{
    QString fileName = QFileDialog::getOpenFileName(
            this, "Open Project", "", "Circuit Files (*.components);;All Files (*)"
    );

    if (!fileName.isEmpty()) {
        // TODO: Load project
        setWindowTitle("Logic Circuit Simulator - " + QFileInfo(fileName).fileName());
    }
}

void MainWindow::onSaveProject()
{
    // TODO: Save project
    QMessageBox::information(this, "Save", "Save functionality will be implemented soon.");
}

void MainWindow::onSaveAsProject()
{
    QString fileName = QFileDialog::getSaveFileName(
            this, "Save Project As", "", "Circuit Files (*.components);;All Files (*)"
    );

    if (!fileName.isEmpty()) {
        // TODO: Save project to file
        setWindowTitle("Logic Circuit Simulator - " + QFileInfo(fileName).fileName());
    }
}

void MainWindow::onExit()
{
    close();
}

void MainWindow::onUndo()
{
    // TODO: Implement undo
    canvas->undo();
}

void MainWindow::onRedo()
{
    // TODO: Implement redo
    canvas->redo();
}

void MainWindow::onZoomIn()
{
    canvas->zoomIn();
}

void MainWindow::onZoomOut()
{
    canvas->zoomOut();
}

void MainWindow::onZoomReset()
{
    canvas->resetZoom();
}

void MainWindow::toggleGrid()
{
    showGrid = !showGrid;
    canvas->showGridLines(showGrid);
}

void MainWindow::toggleSnapToGrid()
{
    snapToGrid = !snapToGrid;
    canvas->setSnapToGrid(snapToGrid);
}

void MainWindow::updatePositionLabel(const QPointF &pos)
{
    positionLabel->setText(QString("Position: (%1, %2)").arg(pos.x()).arg(pos.y()));
}

void MainWindow::updateZoomLabel(qreal zoom)
{
    zoomLabel->setText(QString("Zoom: %1%").arg(static_cast<int>(zoom * 100)));
}