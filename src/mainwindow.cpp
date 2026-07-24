#include "mainwindow.h"
#include "ui/canvas.h"
#include <QApplication>
#include <QMessageBox>
#include <QFileDialog>
#include <QCloseEvent>

MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent)
        , showGrid(true)
        , gridSize(20)
        , snapToGrid(true)
        , currentZoom(1.0)
{
    setWindowTitle("Logic Circuit Simulator");
    setMinimumSize(1200, 800);
    setupUI();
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