#pragma once
#ifndef USERWINDOW_H
#define USERWINDOW_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QTableView>
#include <QLineEdit>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDesktopServices>
#include <QUrl>
#include <QHeaderView>
#include "trenchCoatController.h"
#include "CartTableModel.h"
#include "barChartWidget.h"
#include <vector>

class UserWindow : public QWidget {
    Q_OBJECT
signals:
    void backToMain();
public:
    UserWindow(TrenchCoatController& controller, QWidget* parent = nullptr);

signals:
    void backToMain();

private:
    TrenchCoatController& controller;
    std::vector<TrenchCoat> shoppingCart;
    double totalAmount;
    CartTableModel* cartModel;
    QTableView* cartView;

    void BrowseButtons();
    void viewShoppingCart();
    void exportCartToCSV() const;
    void exportCartToHTML() const;
    void showCartBarChart();
};

#endif // USERWINDOW_H