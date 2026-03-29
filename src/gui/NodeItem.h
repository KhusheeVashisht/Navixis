#ifndef NODEITEM_H
#define NODEITEM_H

#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QObject>

class NodeItem : public QObject, public QGraphicsEllipseItem {
    Q_OBJECT

public:
    enum NodeType { Normal, Source, Destination };

    NodeItem(const QString& name, const QPointF& position, QGraphicsItem* parent = nullptr);

    QString getName() const { return nodeName; }
    void setNodeType(NodeType type);
    NodeType getNodeType() const { return nodeType; }

signals:
    void nodeClicked(NodeItem* node);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;

private:
    QString nodeName;
    QGraphicsTextItem* label;
    NodeType nodeType;
};

#endif