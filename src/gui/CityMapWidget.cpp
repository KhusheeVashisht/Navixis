#include "CityMapWidget.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QPaintEvent>

CityMapWidget::CityMapWidget(QWidget *parent) : QWidget(parent) {
    setStyleSheet("background-color: lightgray;");
}

CityMapWidget::~CityMapWidget() {}

void CityMapWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Define node positions
    QPointF home(100, 100);
    QPointF market(300, 100);
    QPointF hospital(500, 200);
    QPointF school(300, 300);
    QPointF workshop(500, 400);

    // Draw nodes as circles
    painter.setBrush(QBrush(Qt::white));
    painter.setPen(QPen(Qt::black, 2));
    int radius = 30;
    painter.drawEllipse(home, radius, radius);
    painter.drawEllipse(market, radius, radius);
    painter.drawEllipse(hospital, radius, radius);
    painter.drawEllipse(school, radius, radius);
    painter.drawEllipse(workshop, radius, radius);

    // Draw labels
    painter.setPen(QPen(Qt::black));
    painter.drawText(home.toPoint() + QPoint(0, 50), "Home");
    painter.drawText(market.toPoint() + QPoint(0, 50), "Market");
    painter.drawText(hospital.toPoint() + QPoint(0, 50), "Hospital");
    painter.drawText(school.toPoint() + QPoint(0, 50), "School");
    painter.drawText(workshop.toPoint() + QPoint(0, 50), "Workshop");

    // Draw roads
    painter.setPen(QPen(Qt::blue, 3));
    painter.drawLine(home, market);
    painter.drawLine(market, hospital);
    painter.drawLine(market, school);
    painter.drawLine(school, workshop);
}