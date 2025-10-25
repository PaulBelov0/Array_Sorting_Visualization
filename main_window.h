#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QPointer>
#include <QPushButton>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QSpinBox>

#include "visualization_widget.h"

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
protected:
    void resizeEvent(QResizeEvent* event) override;
private:
    QPointer<QWidget> m_topBar;
    QPointer<VisualizationWidget> m_visWidget;
};
#endif // MAIN_WINDOW_H
