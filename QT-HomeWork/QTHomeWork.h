#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_QTHomeWork.h"

class QTHomeWork : public QMainWindow
{
    Q_OBJECT

public:
    QTHomeWork(QWidget *parent = nullptr);
    ~QTHomeWork();

private:
    Ui::QTHomeWorkClass ui;
};
