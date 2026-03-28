#ifndef CITYMAPWIDGET_H
#define CITYMAPWIDGET_H

#include <QWidget>

class CityMapWidget : public QWidget {
    Q_OBJECT

public:
    CityMapWidget(QWidget *parent = nullptr);
    ~CityMapWidget();

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif