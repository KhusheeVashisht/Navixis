#include "MainWindow.h"
#include <QHBoxLayout>
#include <QWidget>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Navixis - Smart Routing Simulator");
    resize(1000, 600);

    // Create central widget
    QWidget *centralWidget = new QWidget;
    setCentralWidget(centralWidget);

    // Create horizontal layout
    QHBoxLayout *layout = new QHBoxLayout(centralWidget);

    // Left panel: Graph View
    QWidget *graphView = new QWidget;
    graphView->setMinimumWidth(400);
    graphView->setStyleSheet("background-color: lightgray;");
    layout->addWidget(graphView);

    // Right panel: Route Info Panel
    QWidget *routeInfo = new QWidget;
    routeInfo->setMinimumWidth(300);
    routeInfo->setStyleSheet("background-color: white;");
    layout->addWidget(routeInfo);

    // Add status bar
    statusBar()->showMessage("Navixis Ready");
}

MainWindow::~MainWindow() {}