#include "CityMapWidget.h"
#include <QGraphicsLineItem>
#include <QPen>
#include <QBrush>

CityMapWidget::CityMapWidget(QWidget *parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setStyleSheet("background-color: lightgray;");

    setupScene();
}

CityMapWidget::~CityMapWidget() {}

void CityMapWidget::setupScene() {
    // Define cities with positions (expanded layout)
    cities = {
        {"Home", QPointF(100, 100)},
        {"Market", QPointF(300, 100)},
        {"Hospital", QPointF(500, 200)},
        {"School", QPointF(300, 300)},
        {"Workshop", QPointF(500, 400)},
        {"Mall", QPointF(100, 250)},
        {"Library", QPointF(200, 350)},
        {"BusStand", QPointF(400, 450)},
        {"RailwayStation", QPointF(600, 300)},
        {"Park", QPointF(450, 50)},
        {"University", QPointF(50, 400)},
        {"Office", QPointF(550, 500)},
        {"Airport", QPointF(700, 100)},
        {"PoliceStation", QPointF(650, 450)},
        {"FireStation", QPointF(600, 550)}
    };

    // Define connections with weights (expanded network)
    connections = {
        {"Home", "Market", 5},
        {"Market", "Hospital", 8},
        {"Market", "School", 6},
        {"School", "Workshop", 4},
        {"Hospital", "Workshop", 3},
        {"Market", "Mall", 4},
        {"Mall", "Library", 3},
        {"Library", "University", 6},
        {"University", "Park", 2},
        {"Park", "Hospital", 7},
        {"Hospital", "RailwayStation", 5},
        {"RailwayStation", "BusStand", 3},
        {"BusStand", "Office", 4},
        {"Office", "Airport", 8},
        {"Airport", "PoliceStation", 6},
        {"PoliceStation", "FireStation", 2},
        {"FireStation", "Workshop", 5},
        {"School", "Library", 4},
        {"School", "Park", 3},
        {"Home", "Mall", 6},
        {"Mall", "Park", 5},
        {"Park", "RailwayStation", 4},
        {"RailwayStation", "Airport", 7},
        {"BusStand", "PoliceStation", 3},
        {"Office", "PoliceStation", 4},
        {"Library", "BusStand", 8},
        {"University", "FireStation", 7},
        {"Workshop", "Office", 6}
    };

    // Create nodes
    for (const auto& city : cities) {
        NodeItem* node = new NodeItem(city.name, city.position);
        connect(node, &NodeItem::nodeClicked, this, [this](NodeItem* clickedNode) {
            emit nodeSelected(clickedNode->getName());
        });
        nodes.push_back(node);
        scene->addItem(node);
    }

    // Create roads
    for (const auto& conn : connections) {
        QString from, to;
        int weight;
        std::tie(from, to, weight) = conn;

        QPointF startPos, endPos;
        for (const auto& city : cities) {
            if (city.name == from) startPos = city.position;
            if (city.name == to) endPos = city.position;
        }

        addRoad(startPos, endPos, weight);
    }

    // Fit the view to show all items with some padding
    QRectF sceneRect = scene->itemsBoundingRect();
    sceneRect.adjust(-50, -50, 50, 50); // Add padding
    fitInView(sceneRect, Qt::KeepAspectRatio);
    setSceneRect(sceneRect);
}

void CityMapWidget::addRoad(const QPointF& start, const QPointF& end, int weight) {
    QGraphicsLineItem* road = new QGraphicsLineItem(start.x(), start.y(), end.x(), end.y());
    road->setPen(QPen(Qt::blue, 3));
    roads.push_back(road);
    scene->addItem(road);

    // Add weight label in the middle of the road
    QPointF mid = (start + end) / 2;
    QGraphicsTextItem* weightLabel = new QGraphicsTextItem(QString::number(weight));
    weightLabel->setPos(mid.x() - 10, mid.y() - 10);
    weightLabel->setDefaultTextColor(Qt::darkBlue);
    scene->addItem(weightLabel);
}

QGraphicsLineItem* CityMapWidget::getRoadItem(const QString& from, const QString& to) {
    for (size_t i = 0; i < connections.size(); ++i) {
        QString connFrom, connTo;
        int weight;
        std::tie(connFrom, connTo, weight) = connections[i];

        if ((connFrom == from && connTo == to) || (connFrom == to && connTo == from)) {
            return roads[i];
        }
    }
    return nullptr;
}

void CityMapWidget::setSourceNode(const QString& nodeName) {
    currentSource = nodeName;
    for (auto* node : nodes) {
        if (node->getName() == nodeName) {
            node->setNodeType(NodeItem::Source);
        } else if (node->getName() != currentDestination) {
            node->setNodeType(NodeItem::Normal);
        }
    }
}

void CityMapWidget::setDestinationNode(const QString& nodeName) {
    currentDestination = nodeName;
    for (auto* node : nodes) {
        if (node->getName() == nodeName) {
            node->setNodeType(NodeItem::Destination);
        } else if (node->getName() != currentSource) {
            node->setNodeType(NodeItem::Normal);
        }
    }
}

void CityMapWidget::highlightPath(const std::vector<QString>& pathNodes) {
    clearHighlights();

    // Highlight path roads in thicker blue
    for (size_t i = 0; i < pathNodes.size() - 1; ++i) {
        QGraphicsLineItem* road = getRoadItem(pathNodes[i], pathNodes[i + 1]);
        if (road) {
            road->setPen(QPen(Qt::blue, 6)); // Thicker line for path
        }
    }
}

void CityMapWidget::clearHighlights() {
    // Reset all roads to normal thickness
    for (auto* road : roads) {
        road->setPen(QPen(Qt::blue, 3));
    }
}

QStringList CityMapWidget::getCityNames() const {
    QStringList names;
    for (const auto& city : cities) {
        names << city.name;
    }
    return names;
}