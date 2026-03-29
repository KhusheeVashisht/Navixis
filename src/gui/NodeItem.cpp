#include "NodeItem.h"
#include <QGraphicsSceneMouseEvent>
#include <QBrush>
#include <QPen>

NodeItem::NodeItem(const QString& name, const QPointF& position, QGraphicsItem* parent)
    : QGraphicsEllipseItem(-35, -35, 70, 70, parent), nodeName(name), nodeType(Normal) {

    setPos(position);
    setBrush(QBrush(Qt::white));
    setPen(QPen(Qt::black, 2));
    setFlag(QGraphicsItem::ItemIsSelectable, true);

    // Create label
    label = new QGraphicsTextItem(name, this);
    label->setPos(-label->boundingRect().width()/2, 40);
    label->setDefaultTextColor(Qt::black);
}

void NodeItem::setNodeType(NodeType type) {
    nodeType = type;
    switch (type) {
        case Source:
            setBrush(QBrush(Qt::green));
            break;
        case Destination:
            setBrush(QBrush(Qt::red));
            break;
        case Normal:
        default:
            setBrush(QBrush(Qt::white));
            break;
    }
}

void NodeItem::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    QGraphicsEllipseItem::mousePressEvent(event);
    emit nodeClicked(this);
}