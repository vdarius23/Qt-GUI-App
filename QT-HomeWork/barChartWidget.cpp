#include "barChartWidget.h"
#include <QPainter>
#include <QPaintEvent>

BarChartWidget::BarChartWidget(QWidget* parent) : QWidget(parent) {}

void BarChartWidget::setData(const std::map<QString, int>& data) {
    chartData = data;
    update();
}

void BarChartWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int barCount = chartData.size();
    if (barCount == 0)
        return;

    int barWidth = width() / (barCount + 1);
    int maxHeight = height() - 100; 


    int maxValue = 0;
    for (const auto& pair : chartData)
        if (pair.second > maxValue) maxValue = pair.second;

    int x = 20;
    int colorIndex = 0;
    std::vector<QColor> colors = {
        Qt::cyan, Qt::red, Qt::green, Qt::magenta,
        Qt::yellow, Qt::blue, Qt::darkCyan, Qt::darkRed
    };

    QFont valueFont = painter.font();
    valueFont.setPointSize(12);
    valueFont.setBold(true);
    painter.setFont(valueFont);
    painter.setPen(Qt::white);

    for (const auto& pair : chartData) {
        int value = pair.second;
        int barHeight = static_cast<int>((double(value) / maxValue) * maxHeight);
        QRect barRect(x, height() - barHeight - 60, barWidth - 10, barHeight);

        QColor color = colors[colorIndex % colors.size()];
        colorIndex++;

        painter.setBrush(color);
        painter.drawRect(barRect);

   
        painter.drawText(barRect.x(), barRect.y() - 20, barRect.width(), 20,
            Qt::AlignHCenter, QString::number(value));

      
        painter.drawText(barRect.x(), height() - 45, barRect.width(), 20,
            Qt::AlignHCenter, pair.first);

        x += barWidth;
    }

 
    QFont axisFont = painter.font();
    axisFont.setBold(true);
    axisFont.setPointSize(12);
    painter.setFont(axisFont);
    painter.setPen(Qt::white);

    // Top: Number of Coats
    painter.drawText(0, 30, width(), 20, Qt::AlignHCenter, "Number of Coats");

    // Bottom: Sizes
    painter.drawText(0, height() - 40, width(), 20, Qt::AlignHCenter, "Sizes");

    
    QFont descFont = painter.font();
    descFont.setItalic(true);
    descFont.setPointSize(10);
    painter.setFont(descFont);
    painter.setPen(QColor(200, 200, 200));  
    painter.drawText(0, height() - 20, width(), 20, Qt::AlignHCenter,
        "This is a bar chart of trench coats");

}
