#include "userWindow.h"
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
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
#include <QShortcut>

UserWindow::UserWindow(TrenchCoatController& controller, QWidget* parent)
    : QWidget(parent), controller(controller), totalAmount(0.0) {
    QVBoxLayout* layout = new QVBoxLayout(this);

    QPushButton* browse = new QPushButton("Browse trench coats");
    QPushButton* viewCart = new QPushButton("View shopping cart");
    QPushButton* exportCSV = new QPushButton("Export cart to CSV");
    QPushButton* exportHTML = new QPushButton("Export cart to HTML");
    QPushButton* barChart = new QPushButton("Show cart bar chart");
    QPushButton* exit = new QPushButton("Back to main menu");

    layout->addWidget(browse);
    layout->addWidget(viewCart);
    layout->addWidget(exportCSV);
    layout->addWidget(exportHTML);
    layout->addWidget(barChart);
    layout->addWidget(exit);

    connect(browse, &QPushButton::clicked, this, &UserWindow::BrowseButtons);
    connect(viewCart, &QPushButton::clicked, this, &UserWindow::viewShoppingCart);
    connect(exportCSV, &QPushButton::clicked, this, &UserWindow::exportCartToCSV);
    connect(exportHTML, &QPushButton::clicked, this, &UserWindow::exportCartToHTML);
    connect(barChart, &QPushButton::clicked, this, &UserWindow::showCartBarChart);
    connect(exit, &QPushButton::clicked, this, &UserWindow::backToMain);
}

void UserWindow::BrowseButtons() {
    QWidget* ask = new QWidget();
    QVBoxLayout* askLayout = new QVBoxLayout(ask);

    QPushButton* submit = new QPushButton("Submit");
    QLineEdit* searchCriteria = new QLineEdit();

    askLayout->addWidget(new QLabel("Enter size (leave empty to show all):"));
    askLayout->addWidget(searchCriteria);
    askLayout->addWidget(submit);

    ask->setLayout(askLayout);
    ask->setWindowTitle("Enter filter");
    ask->setAttribute(Qt::WA_DeleteOnClose);
    ask->show();

    connect(submit, &QPushButton::clicked, [=]() {
        QString size = searchCriteria->text();
        ask->close();

        QWidget* newWidget = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(newWidget);
        QListWidget* listWidget = new QListWidget();

        QPushButton* addButton = new QPushButton("Add to cart");
        QPushButton* nextButton = new QPushButton("Next trench coat");
        QPushButton* backToMenu = new QPushButton("Go back to menu");

        layout->addWidget(listWidget);
        layout->addWidget(addButton);
        layout->addWidget(nextButton);
        layout->addWidget(backToMenu);

        std::vector<TrenchCoat> coats = controller.getTrenchCoatsBySize(size.toStdString());
        if (coats.empty()) {
            QMessageBox::information(newWidget, "No results", "No trench coats found.");
            newWidget->close();
            return;
        }

        int* index = new int(0);
        listWidget->addItem(QString::fromStdString(
            coats[*index].getSize() + ", " + coats[*index].getColour() + ", " +
            std::to_string(coats[*index].getPrice()) + ", " +
            std::to_string(coats[*index].getQuantity()) + ", " +
            coats[*index].getPhotoLink()));

        connect(addButton, &QPushButton::clicked, [=]() mutable {
            if (coats[*index].getQuantity() > 0) {
                shoppingCart.push_back(coats[*index]);
                totalAmount += coats[*index].getPrice();
                QMessageBox::information(newWidget, "Added", "Coat added to cart.");
            } else {
                QMessageBox::warning(newWidget, "Out of Stock", "This coat is out of stock.");
            }
        });

        connect(nextButton, &QPushButton::clicked, [=]() mutable {
            (*index)++;
            if (*index >= coats.size()) {
                QMessageBox::information(newWidget, "End", "No more trench coats.");
                (*index)--;
                return;
            }
            listWidget->clear();
            listWidget->addItem(QString::fromStdString(
                coats[*index].getSize() + ", " + coats[*index].getColour() + ", " +
                std::to_string(coats[*index].getPrice()) + ", " +
                std::to_string(coats[*index].getQuantity()) + ", " +
                coats[*index].getPhotoLink()));
        });

        connect(backToMenu, &QPushButton::clicked, newWidget, &QWidget::close);

        newWidget->setLayout(layout);
        newWidget->setWindowTitle("Browse Trench Coats");
        newWidget->setAttribute(Qt::WA_DeleteOnClose);
        newWidget->show();
    });
}

void UserWindow::viewShoppingCart() {
    QWidget* cartWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(cartWidget);
    cartModel = new CartTableModel(shoppingCart, this);
    cartView = new QTableView();
    cartView->setModel(cartModel);
    cartView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    layout->addWidget(cartView);
    layout->addWidget(new QLabel(QString("Total: $%1").arg(totalAmount, 0, 'f', 2)));
    QPushButton* closeBtn = new QPushButton("Close");
    connect(closeBtn, &QPushButton::clicked, cartWidget, &QWidget::close);
    layout->addWidget(closeBtn);
    cartWidget->setLayout(layout);
    cartWidget->setWindowTitle("Shopping Cart");
    cartWidget->resize(500, 300);
    cartWidget->setAttribute(Qt::WA_DeleteOnClose);
    cartWidget->show();
}

void UserWindow::exportCartToHTML() const {
    if (shoppingCart.empty()) {
        QMessageBox::information(nullptr, "Export Failed", "Shopping cart is empty.");
        return;
    }

    QFile file("shopping_cart.html");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Error", "Could not write to HTML file.");
        return;
    }

    QTextStream out(&file);
    out << "<!DOCTYPE html><html><head><title>Shopping Cart</title></head><body>";
    out << "<h1>Shopping Cart</h1><table border=\"1\"><tr><th>Size</th><th>Colour</th><th>Price</th><th>Quantity</th><th>PhotoLink</th></tr>";
    for (const auto& coat : shoppingCart) {
        out << "<tr>";
        out << "<td>" << QString::fromStdString(coat.getSize()) << "</td>";
        out << "<td>" << QString::fromStdString(coat.getColour()) << "</td>";
        out << "<td>" << QString::number(coat.getPrice(), 'f', 2) << "</td>";
        out << "<td>1</td>";
        out << "<td><a href=\"" << QString::fromStdString(coat.getPhotoLink()) << "\">Link</a></td>";
        out << "</tr>";
    }
    out << "</table></body></html>";
    file.close();
    QDesktopServices::openUrl(QUrl::fromLocalFile("shopping_cart.html"));
}

void UserWindow::exportCartToCSV() const {
    if (shoppingCart.empty()) {
        QMessageBox::information(nullptr, "Export Failed", "Shopping cart is empty.");
        return;
    }

    QFile file("shopping_cart.csv");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Error", "Could not write to CSV file.");
        return;
    }

    QTextStream out(&file);
    out << "Size,Colour,Price,Quantity,PhotoLink\n";
    for (const auto& coat : shoppingCart) {
        out << QString::fromStdString(coat.getSize()) << ","
            << QString::fromStdString(coat.getColour()) << ","
            << QString::number(coat.getPrice(), 'f', 2) << ","
            << "1,"
            << QString::fromStdString(coat.getPhotoLink()) << "\n";
    }

    file.close();
    QDesktopServices::openUrl(QUrl::fromLocalFile("shopping_cart.csv"));
}

void UserWindow::showCartBarChart() {
    if (shoppingCart.empty()) {
        QMessageBox::information(nullptr, "Bar Chart", "Shopping cart is empty.");
        return;
    }
    std::map<QString, int> data;
    for (const auto& coat : shoppingCart) {
        QString size = QString::fromStdString(coat.getSize());
        data[size]++;
    }
    QWidget* chartWindow = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(chartWindow);
    BarChartWidget* chart = new BarChartWidget();
    chart->setData(data);
    layout->addWidget(chart);
    QPushButton* closeBtn = new QPushButton("Close");
    connect(closeBtn, &QPushButton::clicked, chartWindow, &QWidget::close);
    layout->addWidget(closeBtn);
    chartWindow->setLayout(layout);
    chartWindow->setWindowTitle("Cart Bar Chart");
    chartWindow->resize(600, 400);
    chartWindow->setAttribute(Qt::WA_DeleteOnClose);
    chartWindow->show();
}
