#include "MainWindow.h"
#include "CityMapWidget.h"
#include "graph/Graph.h"
#include "routing/RouteCalculator.h"
#include "traversal/BFS.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSplitter>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QStatusBar>
#include <QGroupBox>
#include <QFormLayout>
#include <QMessageBox>
#include <queue>
#include <limits>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), graph(nullptr) {
    setWindowTitle("Navixis - Smart Routing Simulator");
    resize(1200, 700);

    setupGraph();
    setupUI();

    statusBar()->showMessage("Navixis Ready - Select source and destination to find shortest path");
}

MainWindow::~MainWindow() {
    delete graph;
}

void MainWindow::setupUI() {
    // Create central widget
    QWidget *centralWidget = new QWidget;
    setCentralWidget(centralWidget);

    // Create splitter for resizable panels
    splitter = new QSplitter(Qt::Horizontal, centralWidget);

    // Left panel: City Map
    cityMap = new CityMapWidget;
    cityMap->setMinimumWidth(500);
    splitter->addWidget(cityMap);

    // Right panel: Control Panel
    controlPanel = new QWidget;
    controlPanel->setMinimumWidth(300);
    controlPanel->setMaximumWidth(400);
    controlPanel->setStyleSheet("background-color: #f8f9fa; padding: 10px;");
    splitter->addWidget(controlPanel);

    // Set splitter proportions (70% map, 30% controls)
    splitter->setStretchFactor(0, 7);
    splitter->setStretchFactor(1, 3);

    // Setup control panel layout
    QVBoxLayout* panelLayout = new QVBoxLayout(controlPanel);

    // Title
    QLabel* titleLabel = new QLabel("Route Planner");
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; margin-bottom: 20px;");
    panelLayout->addWidget(titleLabel);

    // Source selection
    QGroupBox* sourceGroup = new QGroupBox("Source");
    QVBoxLayout* sourceLayout = new QVBoxLayout(sourceGroup);
    sourceLabel = new QLabel("Select Source City:");
    sourceCombo = new QComboBox;
    sourceCombo->addItems(cityMap->getCityNames());
    sourceLayout->addWidget(sourceLabel);
    sourceLayout->addWidget(sourceCombo);
    panelLayout->addWidget(sourceGroup);

    // Destination selection
    QGroupBox* destGroup = new QGroupBox("Destination");
    QVBoxLayout* destLayout = new QVBoxLayout(destGroup);
    destLabel = new QLabel("Select Destination City:");
    destCombo = new QComboBox;
    destCombo->addItems(cityMap->getCityNames());
    destLayout->addWidget(destLabel);
    destLayout->addWidget(destCombo);
    panelLayout->addWidget(destGroup);

    // Find path button
    findPathButton = new QPushButton("Find Shortest Path");
    findPathButton->setStyleSheet("QPushButton { background-color: #007bff; color: white; "
                                  "padding: 10px; font-size: 14px; border-radius: 5px; }"
                                  "QPushButton:hover { background-color: #0056b3; }");
    findPathButton->setEnabled(false);
    panelLayout->addWidget(findPathButton);

    // Result display
    resultLabel = new QLabel("Select source and destination to calculate path");
    resultLabel->setStyleSheet("font-size: 12px; color: #666; margin-top: 10px; "
                               "padding: 10px; background-color: white; border-radius: 3px;");
    resultLabel->setWordWrap(true);
    panelLayout->addWidget(resultLabel);

    // Add stretch to push everything to top
    panelLayout->addStretch();

    // Set main layout
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->addWidget(splitter);

    // Connect signals
    connect(sourceCombo, QOverload<const QString&>::of(&QComboBox::currentTextChanged),
            this, &MainWindow::onSourceChanged);
    connect(destCombo, QOverload<const QString&>::of(&QComboBox::currentTextChanged),
            this, &MainWindow::onDestinationChanged);
    connect(findPathButton, &QPushButton::clicked, this, &MainWindow::onFindPathClicked);
    connect(cityMap, &CityMapWidget::nodeSelected, this, &MainWindow::onNodeClicked);
}

void MainWindow::setupGraph() {
    cityNames = {"Home", "Market", "Hospital", "School", "Workshop", "Mall", "Library",
                 "BusStand", "RailwayStation", "Park", "University", "Office", "Airport",
                 "PoliceStation", "FireStation"};
    graph = new Graph(15);

    // Add edges with weights (distances) - expanded network
    graph->addEdge(0, 1, 5);   // Home -> Market
    graph->addEdge(1, 2, 8);   // Market -> Hospital
    graph->addEdge(1, 3, 6);   // Market -> School
    graph->addEdge(3, 4, 4);   // School -> Workshop
    graph->addEdge(2, 4, 3);   // Hospital -> Workshop
    graph->addEdge(1, 5, 4);   // Market -> Mall
    graph->addEdge(5, 6, 3);   // Mall -> Library
    graph->addEdge(6, 10, 6);  // Library -> University
    graph->addEdge(10, 9, 2);  // University -> Park
    graph->addEdge(9, 2, 7);   // Park -> Hospital
    graph->addEdge(2, 8, 5);   // Hospital -> RailwayStation
    graph->addEdge(8, 7, 3);   // RailwayStation -> BusStand
    graph->addEdge(7, 11, 4);  // BusStand -> Office
    graph->addEdge(11, 12, 8); // Office -> Airport
    graph->addEdge(12, 13, 6); // Airport -> PoliceStation
    graph->addEdge(13, 14, 2); // PoliceStation -> FireStation
    graph->addEdge(14, 4, 5);  // FireStation -> Workshop
    graph->addEdge(3, 6, 4);   // School -> Library
    graph->addEdge(3, 9, 3);   // School -> Park
    graph->addEdge(0, 5, 6);   // Home -> Mall
    graph->addEdge(5, 9, 5);   // Mall -> Park
    graph->addEdge(9, 8, 4);   // Park -> RailwayStation
    graph->addEdge(8, 12, 7);  // RailwayStation -> Airport
    graph->addEdge(7, 13, 3);  // BusStand -> PoliceStation
    graph->addEdge(11, 13, 4); // Office -> PoliceStation
    graph->addEdge(6, 7, 8);   // Library -> BusStand
    graph->addEdge(10, 14, 7); // University -> FireStation
    graph->addEdge(4, 11, 6);  // Workshop -> Office
}

void MainWindow::onSourceChanged(const QString& source) {
    cityMap->setSourceNode(source);
    updateFindButton();
}

void MainWindow::onDestinationChanged(const QString& destination) {
    cityMap->setDestinationNode(destination);
    updateFindButton();
}

void MainWindow::onNodeClicked(const QString& nodeName) {
    // If no source selected, set as source
    if (sourceCombo->currentText().isEmpty() || sourceCombo->currentText() == "Select...") {
        sourceCombo->setCurrentText(nodeName);
    }
    // Otherwise set as destination
    else if (destCombo->currentText().isEmpty() || destCombo->currentText() == "Select...") {
        destCombo->setCurrentText(nodeName);
    }
    // If both are set, replace destination
    else {
        destCombo->setCurrentText(nodeName);
    }
}

void MainWindow::onFindPathClicked() {
    QString source = sourceCombo->currentText();
    QString destination = destCombo->currentText();

    if (source.isEmpty() || destination.isEmpty() || source == destination) {
        resultLabel->setText("Please select different source and destination cities.");
        resultLabel->setStyleSheet("font-size: 12px; color: #dc3545; margin-top: 10px; "
                                   "padding: 10px; background-color: #f8d7da; border-radius: 3px;");
        cityMap->clearHighlights();

        // Show warning popup for invalid selection
        QMessageBox::warning(this, "Invalid Selection",
                           "Please select different source and destination cities.");
        return;
    }

    int startIdx = getNodeIndex(source);
    int endIdx = getNodeIndex(destination);

    std::vector<int> path = findShortestPath(startIdx, endIdx);

    if (path.empty()) {
        resultLabel->setText("No path found between selected cities.");
        resultLabel->setStyleSheet("font-size: 12px; color: #dc3545; margin-top: 10px; "
                                   "padding: 10px; background-color: #f8d7da; border-radius: 3px;");
        cityMap->clearHighlights();

        // Show warning popup for no route found
        QMessageBox::warning(this, "No Route Found",
                           "No valid route exists between the selected cities.");
        return;
    }

    // Convert path indices to city names
    std::vector<QString> pathNodes;
    for (int idx : path) {
        pathNodes.push_back(getNodeName(idx));
    }

    // Highlight the path on the map
    cityMap->highlightPath(pathNodes);

    // Calculate total distance
    RouteCalculator calculator;
    int totalDistance = calculator.calculateCost(*graph, path);

    // Display result
    QString pathString;
    for (size_t i = 0; i < pathNodes.size(); ++i) {
        pathString += pathNodes[i];
        if (i < pathNodes.size() - 1) pathString += " → ";
    }

    resultLabel->setText(QString("Shortest Path: %1\nTotal Distance: %2 units")
                        .arg(pathString).arg(totalDistance));
    resultLabel->setStyleSheet("font-size: 12px; color: #155724; margin-top: 10px; "
                               "padding: 10px; background-color: #d4edda; border-radius: 3px;");

    statusBar()->showMessage(QString("Found path from %1 to %2 (distance: %3)")
                           .arg(source).arg(destination).arg(totalDistance));

    // Show success popup with route details
    QString message = QString("Shortest path from %1 to %2:\n\n%3\n\nTotal Distance: %4 units")
                     .arg(source).arg(destination).arg(pathString).arg(totalDistance);

    QMessageBox::information(this, "Route Found", message);
}

void MainWindow::updateFindButton() {
    bool enabled = !sourceCombo->currentText().isEmpty() &&
                   !destCombo->currentText().isEmpty() &&
                   sourceCombo->currentText() != destCombo->currentText();
    findPathButton->setEnabled(enabled);
}

std::vector<int> MainWindow::findShortestPath(int start, int end) {
    int V = graph->getVertices();
    std::vector<int> dist(V, std::numeric_limits<int>::max());
    std::vector<int> parent(V, -1);
    std::vector<bool> visited(V, false);

    dist[start] = 0;

    // Priority queue for Dijkstra's algorithm
    using T = std::pair<int, int>; // distance, vertex
    std::priority_queue<T, std::vector<T>, std::greater<T>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        const auto& adjMatrix = graph->getAdjMatrix();
        for (int v = 0; v < V; ++v) {
            if (adjMatrix[u][v] > 0 && !visited[v]) {
                int weight = adjMatrix[u][v];
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
    }

    // Reconstruct path
    std::vector<int> path;
    if (dist[end] != std::numeric_limits<int>::max()) {
        for (int at = end; at != -1; at = parent[at]) {
            path.push_back(at);
        }
        std::reverse(path.begin(), path.end());
    }

    return path;
}

int MainWindow::getNodeIndex(const QString& nodeName) const {
    for (int i = 0; i < cityNames.size(); ++i) {
        if (cityNames[i] == nodeName) return i;
    }
    return -1;
}

QString MainWindow::getNodeName(int index) const {
    if (index >= 0 && index < cityNames.size()) {
        return cityNames[index];
    }
    return QString();
}