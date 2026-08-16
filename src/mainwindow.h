#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QToolBar>
#include <QMenuBar>
#include <QMenu>
#include <QStatusBar>
#include <QLabel>
#include <QDockWidget>
#include <QListWidget>
#include <QSlider>
#include <QSpinBox>
#include "components/component.h"

class Canvas;
class ComponentListWidget;

class MainWindow : public QMainWindow
{
Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setupUI();
    void createMenus();
    void createToolBar();
    void createStatusBar();
    void createComponentLibrary();
    void createPropertiesPanel();
    void connectSignals();

    QString m_selectedComponentType;
    bool m_isPlacingComponent;

    // UI Components
    Canvas *canvas;
    QGraphicsScene *scene;

    QToolBar *mainToolBar;
    QToolBar *componentToolBar;

    QMenu *fileMenu;
    QMenu *editMenu;
    QMenu *viewMenu;
    QMenu *simulateMenu;

    QDockWidget *componentDock;
    ComponentListWidget *componentList;

    QDockWidget *propertiesDock;

    QStatusBar *statusBar;
    QLabel *positionLabel;
    QLabel *zoomLabel;

    Component* createComponentFromType(const QString &type);

    // Grid settings
    bool showGrid;
    int gridSize;
    bool snapToGrid;

    // Zoom
    qreal currentZoom;

private slots:
    void onNewProject();
    void onOpenProject();
    void onSaveProject();
    void onSaveAsProject();
    void onExit();

    void onUndo();
    void onRedo();

    void onZoomIn();
    void onZoomOut();
    void onZoomReset();

    void toggleGrid();
    void toggleSnapToGrid();

    void updatePositionLabel(const QPointF &pos);
    void updateZoomLabel(qreal zoom);
    void onComponentSelected(const QString &componentType);

    void onCanvasClicked(const QPointF &pos);
};

#endif