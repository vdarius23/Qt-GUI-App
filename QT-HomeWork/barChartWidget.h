
#pragma once
#include <QWidget>
#include <map>
#include <QString>

class BarChartWidget : public QWidget {
    Q_OBJECT

public:
    BarChartWidget(QWidget* parent = nullptr);

    void setData(const std::map<QString, int>& data);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    std::map<QString, int> chartData;
};
