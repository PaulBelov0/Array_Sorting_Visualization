#include "main_window.h"

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Array Sorting Visualization");

    setMinimumSize(800, 500);
    QVBoxLayout* layout = new QVBoxLayout(this);

    m_topBar = new QWidget(this);
    QHBoxLayout* topLayout = new QHBoxLayout(m_topBar);
    QString greenBtnQss = R"(QPushButton {
                            background-color: #4CAF50;
                            border: none;
                            color: white;
                            padding: 8px 16px;
                            border-radius: 4px;
                            }
                            QPushButton:hover {
                                background-color: #66BB6A;
                            }
                            QPushButton:pressed {
                                background-color: #388E3C;
                            })";

    QString redBtnQss = R"(QPushButton {
                            background-color: #F44336;
                            border: none;
                            color: white;
                            padding: 8px 16px;
                            border-radius: 4px;
                            }
                            QPushButton:hover {
                                background-color: #EF5350;
                            }
                            QPushButton:pressed {
                                background-color: #D32F2F;
                            })";

    QString blueBtnQss = R"(QPushButton {
                            background-color: #2196F3;
                            border: none;
                            color: white;
                            padding: 8px 16px;
                            border-radius: 4px;
                            }
                            QPushButton:hover {
                                background-color: #42A5F5;
                            }
                            QPushButton:pressed {
                                background-color: #1976D2;
                            })";

    QSpinBox* elementsCounter = new QSpinBox(this);
    elementsCounter->setMinimum(10);
    elementsCounter->setMaximum(100000);
    elementsCounter->setStyleSheet("QSpinBox::up-button, QSpinBox::down-button { width: 0px; }");
    elementsCounter->setValue(100);

    QPushButton* generateRandBtn = new QPushButton("Generate", this);
    generateRandBtn->setStyleSheet(greenBtnQss);

    QPushButton* stopBtn = new QPushButton("Stop", this);
    stopBtn->setStyleSheet(redBtnQss);

    QPushButton* bubbleSortBtn = new QPushButton("Bubble Sort", this);
    bubbleSortBtn->setStyleSheet(blueBtnQss);

    QPushButton* mergeSortBtn = new QPushButton("Merge Sort", this);
    mergeSortBtn->setStyleSheet(blueBtnQss);

    QPushButton* quickSortBtn = new QPushButton("Quick Sort", this);
    quickSortBtn->setStyleSheet(blueBtnQss);

    QLabel* separate = new QLabel("    ", this);

    topLayout->addWidget(elementsCounter);
    topLayout->addWidget(generateRandBtn);
    topLayout->addWidget(stopBtn);
    topLayout->addWidget(separate, 0, Qt::AlignCenter);
    topLayout->addWidget(bubbleSortBtn);
    topLayout->addWidget(mergeSortBtn);
    topLayout->addWidget(quickSortBtn);


    m_visWidget = new VisualizationWidget(this);
    m_visWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    layout->addWidget(m_topBar, Qt::AlignCenter);
    layout->addWidget(m_visWidget, Qt::AlignCenter);

    connect(generateRandBtn, &QPushButton::clicked, [this, elementsCounter] { m_visWidget->generateRandom(elementsCounter->value()); });
    connect(bubbleSortBtn, &QPushButton::clicked, m_visWidget, &VisualizationWidget::startBubbleSorting);
    connect(mergeSortBtn, &QPushButton::clicked, m_visWidget, &VisualizationWidget::startMergeSorting);
    connect(quickSortBtn, &QPushButton::clicked, m_visWidget, &VisualizationWidget::startQuickSorting);
    connect(stopBtn, &QPushButton::clicked, m_visWidget, &VisualizationWidget::STOP);
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    m_topBar->setFixedSize(static_cast<int>(width() * 0.9), static_cast<int>(this->height() / 5));
}
