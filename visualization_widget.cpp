#include "visualization_widget.h"

VisualizationWidget::VisualizationWidget(QWidget* parent) : QWidget(parent) {setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); m_stop = false;}

void VisualizationWidget::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    if (m_elements.empty()) return;

    int widgetWidth = this->width();
    int widgetHeight = this->height();

    int maxValue = 0;
    for (const auto& element : m_elements)
    {
        if (element.value > maxValue) maxValue = element.value;
    }

    double barWidth = (double)widgetWidth / m_elements.size();

    for (int i = 0; i < m_elements.size(); ++i)
    {
        double barHeight = (double)m_elements[i].value / maxValue * widgetHeight;

        painter.setBrush(m_elements[i].color);
        painter.setPen(m_elements[i].color);

        QRectF barRect(i * barWidth, widgetHeight - barHeight,
                       barWidth - 1, barHeight);
        painter.drawRect(barRect);
    }
}

void VisualizationWidget::generateRandom(int count)
{
    m_stop = false;
    m_elements.clear();

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, count);

    for (int i = 0; i < count; ++i) {
        int value = dist(gen);
        m_elements.push_back(SortElement(value));
    }
    update();
}

void VisualizationWidget::STOP()
{
    m_stop = true;
}

void VisualizationWidget::startBubbleSorting()
{
    m_stop = false;
    if (m_elements.empty())
        generateRandom(10);

    for (size_t i = 0; i < m_elements.size() - 1; ++i)
    {
        for (size_t j = 0; j < m_elements.size() - i - 1; ++j)
        {
            if (m_stop) return;

            highlightTemporarily({
                                     static_cast<int>(j),
                                     static_cast<int>(j + 1)
                                 }, Qt::red, 10);

            if (m_elements[j].value > m_elements[j + 1].value)
            {
                std::swap(m_elements[j], m_elements[j + 1]);
            }
        }
    }

    for (int i = 0; i < m_elements.size(); ++i)
    {
        m_elements.at(i).color = Qt::green;
        update();
        QTime dieTime = QTime::currentTime().addMSecs(5);
        while (QTime::currentTime() < dieTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        }
    }
}

void VisualizationWidget::startMergeSorting()
{
    m_stop = false;
    if (m_elements.empty())
        generateRandom(10);

    std::function<void(int, int)> mergeSort;
    mergeSort = [&](int left, int right) {
        if (left >= right) return;

        int mid = left + (right - left) / 2;

        mergeSort(left, mid);
        mergeSort(mid + 1, right);

        std::vector<SortElement> temp;
        int i = left, j = mid + 1;

        while (i <= mid && j <= right) {
            if (m_stop) return;

            highlightTemporarily({i, j}, Qt::red);
            QCoreApplication::processEvents();
            QThread::msleep(10);

            if (m_elements[i].value <= m_elements[j].value)
            {
                temp.push_back(m_elements[i++]);
            }
            else
            {
                temp.push_back(m_elements[j++]);
            }
        }

        while (i <= mid) temp.push_back(m_elements[i++]);
        while (j <= right) temp.push_back(m_elements[j++]);

        for (size_t idx = 0; idx < temp.size(); ++idx)
        {
            if (m_stop) return;
            m_elements[left + idx] = temp[idx];
            highlightTemporarily({static_cast<int>(left + idx)}, Qt::red);
            QCoreApplication::processEvents();
            QThread::msleep(10);
        }
        update();
    };

    if (!m_elements.empty())
    {
        mergeSort(0, m_elements.size() - 1);
    }

    for (auto& element : m_elements)
    {
        if (m_stop) return;

        element.color = Qt::green;

        update();

        QTime dieTime = QTime::currentTime().addMSecs(5);

        while (QTime::currentTime() < dieTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        }
    }
    update();
}

void VisualizationWidget::startQuickSorting()
{
    m_stop = false;
    if (m_elements.empty())
        generateRandom(10);

    std::stack<std::pair<int, int>> stack;
    stack.push({0, m_elements.size() - 1});

    while (!stack.empty())
    {
        if (m_stop) return;
        auto [low, high] = stack.top();
        stack.pop();

        if (low >= high) continue;

        int pivot = m_elements[high].value;
        int i = low - 1;

        highlightTemporarily({high}, Qt::red, 10);

        for (int j = low; j < high; ++j)
        {
            if (m_stop) return;

            highlightTemporarily({j, high}, Qt::red, 10);

            if (m_elements[j].value < pivot)
            {
                i++;
                if (i != j)
                {
                    std::swap(m_elements[i], m_elements[j]);
                    highlightTemporarily({i, j}, Qt::red, 10);
                }
            }
        }

        std::swap(m_elements[i + 1], m_elements[high]);
        highlightTemporarily({i + 1, high}, Qt::red, 10);

        int pi = i + 1;

        stack.push({pi + 1, high});
        stack.push({low, pi - 1});
    }

    for (auto& element : m_elements) {
        if (m_stop) return;
        element.color = Qt::green;
        update();
        QTime dieTime = QTime::currentTime().addMSecs(5);
        while (QTime::currentTime() < dieTime) {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        }
    }
    update();
}

void VisualizationWidget::highlightTemporarily(const std::vector<int>& indices, QColor color, int delayMs)
{
    std::vector<QColor> originalColors;
    for (int idx : indices)
    {
        if (idx >= 0 && idx < m_elements.size())
        {
            originalColors.push_back(m_elements[idx].color);
            m_elements[idx].color = color;
        }
    }
    update();

    QTime dieTime = QTime::currentTime().addMSecs(delayMs);
    while (QTime::currentTime() < dieTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
    }

    for (size_t i = 0; i < indices.size(); ++i)
    {
        if (i < originalColors.size())
        {
            m_elements[indices[i]].color = originalColors[i];
        }
    }
    update();
}


void VisualizationWidget::highlightTemporarily(int index, QColor color, int delayMs)
{
    highlightTemporarily(std::vector<int>{index}, color, delayMs);
}
