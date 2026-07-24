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
}

MainWindow::~MainWindow()
{
}