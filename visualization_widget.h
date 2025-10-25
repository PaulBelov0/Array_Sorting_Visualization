#ifndef VISUALIZATION_WIDGET_H
#define VISUALIZATION_WIDGET_H

#include <QObject>
#include <QWidget>
#include <QPainter>
#include <QColor>
#include <QTime>
#include <QEventLoop>
#include <QCoreApplication>
#include <QThread>
#include <QDebug>
#include <QTimer>

#include <functional>
#include <vector>
#include <stack>
#include <random>
#include <thread>
#include <chrono>

class VisualizationWidget : public QWidget
{
    struct SortElement
    {
        SortElement() {};
        SortElement(int val) { value = val; color = QColor(140, 140, 140);}
        QColor color;
        int value;
    };

    Q_OBJECT
public:
    VisualizationWidget(QWidget* parent = nullptr);
    bool isEmpty() { return m_elements.empty(); }

    void setData(const std::vector<SortElement>& newElements) {
        m_elements = newElements;
        update();
    }
signals:

public slots:
    void generateRandom(int count);
    void startBubbleSorting();
    void startMergeSorting();
    void startQuickSorting();
    void STOP();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void highlightTemporarily(const std::vector<int>& indices, QColor color = Qt::red, int delayMs = 100);
    void highlightTemporarily(int index, QColor color = Qt::red, int delayMs = 100);

    std::vector<SortElement> m_elements;
    bool m_stop;
};

#endif // VISUALIZATION_WIDGET_H
