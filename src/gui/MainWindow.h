#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSplitter>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include "CityMapWidget.h"
#include "graph/Graph.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSourceChanged(const QString& source);
    void onDestinationChanged(const QString& destination);
    void onFindPathClicked();
    void onNodeClicked(const QString& nodeName);

private:
    void setupUI();
    void setupGraph();
    void updateFindButton();  // Add this method declaration
    std::vector<int> findShortestPath(int start, int end);
    int getNodeIndex(const QString& nodeName) const;
    QString getNodeName(int index) const;

    QSplitter* splitter;
    CityMapWidget* cityMap;
    QWidget* controlPanel;

    QLabel* sourceLabel;
    QComboBox* sourceCombo;
    QLabel* destLabel;
    QComboBox* destCombo;
    QPushButton* findPathButton;
    QLabel* resultLabel;

    Graph* graph;
    QStringList cityNames;
};

#endif