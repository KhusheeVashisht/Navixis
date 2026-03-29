#ifndef CITYMAPWIDGET_H
#define CITYMAPWIDGET_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <vector>
#include "NodeItem.h"

class CityMapWidget : public QGraphicsView {
    Q_OBJECT

public:
    CityMapWidget(QWidget *parent = nullptr);
    ~CityMapWidget();

    void setSourceNode(const QString& nodeName);
    void setDestinationNode(const QString& nodeName);
    void highlightPath(const std::vector<QString>& pathNodes);
    void clearHighlights();

    QStringList getCityNames() const;

signals:
    void nodeSelected(const QString& nodeName);

private:
    void setupScene();
    void addRoad(const QPointF& start, const QPointF& end, int weight = 1);
    QGraphicsLineItem* getRoadItem(const QString& from, const QString& to);

    QGraphicsScene* scene;
    std::vector<NodeItem*> nodes;
    std::vector<QGraphicsLineItem*> roads;
    QString currentSource;
    QString currentDestination;

    // City positions and connections
    struct City {
        QString name;
        QPointF position;
    };
    std::vector<City> cities;
    std::vector<std::tuple<QString, QString, int>> connections; // from, to, weight
};

#endif