#include "adminWindow.h"
#include <QHeaderView>
#include <QShortcut>

AdminWindow::AdminWindow(TrenchCoatController& controller, QWidget* parent): QWidget(parent), controller(controller) {
    QVBoxLayout* layout = new QVBoxLayout(this);

    QPushButton* viewAll = new QPushButton("View all trench coats");
    QPushButton* add = new QPushButton("Add trench coat");
    QPushButton* remove = new QPushButton("Remove trench coat");
    QPushButton* update = new QPushButton("Update trench coat");
    undoButton = new QPushButton("Undo");
    redoButton = new QPushButton("Redo");
    QPushButton* exit = new QPushButton("Back to main menu");

    trenchView = new QTableView();
    model = new TrenchCoatTableModel(controller, this);
    trenchView->setModel(model);
    trenchView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    layout->addWidget(viewAll);
    layout->addWidget(trenchView);
    layout->addWidget(add);
    layout->addWidget(remove);
    layout->addWidget(update);
    layout->addWidget(undoButton);
    layout->addWidget(redoButton);
    layout->addWidget(exit);

    connect(viewAll, &QPushButton::clicked, this, &AdminWindow::refreshView);
    connect(add, &QPushButton::clicked, this, &AdminWindow::addElem);
    connect(remove, &QPushButton::clicked, this, &AdminWindow::deleteElem);
    connect(update, &QPushButton::clicked, this, &AdminWindow::updateElem);
    connect(undoButton, &QPushButton::clicked, [this]() { undoRedoManager.undo(); model->refresh(); });
    connect(redoButton, &QPushButton::clicked, [this]() { undoRedoManager.redo(); model->refresh(); });
    QShortcut* undoSc = new QShortcut(QKeySequence("Ctrl+Z"), this);
    QShortcut* redoSc = new QShortcut(QKeySequence("Ctrl+Y"), this);
    connect(undoSc, &QShortcut::activated, [this]() { undoRedoManager.undo(); model->refresh(); });
    connect(redoSc, &QShortcut::activated, [this]() { undoRedoManager.redo(); model->refresh(); });
    connect(exit, &QPushButton::clicked, this, &AdminWindow::backToMain);

    refreshView();
}

void AdminWindow::refreshView() {
    model->refresh();
}

void AdminWindow::addElem() {
    QWidget* addWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(addWidget);
    QLineEdit* sizeEdit = new QLineEdit();
    QLineEdit* colourEdit = new QLineEdit();
    QDoubleSpinBox* priceEdit = new QDoubleSpinBox();
    priceEdit->setMaximum(100000);
    QSpinBox* quantityEdit = new QSpinBox();
    quantityEdit->setMaximum(100000);
    QLineEdit* linkEdit = new QLineEdit();
    QPushButton* submit = new QPushButton("Submit");
    layout->addWidget(new QLabel("Size:"));
    layout->addWidget(sizeEdit);
    layout->addWidget(new QLabel("Colour:"));
    layout->addWidget(colourEdit);
    layout->addWidget(new QLabel("Price:"));
    layout->addWidget(priceEdit);
    layout->addWidget(new QLabel("Quantity:"));
    layout->addWidget(quantityEdit);
    layout->addWidget(new QLabel("Photo Link:"));
    layout->addWidget(linkEdit);
    layout->addWidget(submit);
    addWidget->setLayout(layout);
    addWidget->setWindowTitle("Add Trench Coat");
    addWidget->setAttribute(Qt::WA_DeleteOnClose);
    addWidget->show();

    connect(submit, &QPushButton::clicked, [=]() {
        std::string size = sizeEdit->text().toStdString();
        std::string colour = colourEdit->text().toStdString();
        double price = priceEdit->value();
        int quantity = quantityEdit->value();
        std::string link = linkEdit->text().toStdString();
        try {
            auto cmd = std::make_unique<AddCommand>(controller, size, colour, price, quantity, link);
            undoRedoManager.executeCmd(std::move(cmd));
            model->refresh();
            addWidget->close();
        } catch (std::exception& e) {
            QMessageBox::warning(this, "Error", e.what());
        }
    });
}

void AdminWindow::deleteElem() {
    QModelIndex index = trenchView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Error", "No item selected");
        return;
    }
    int row = index.row();
    try {
        auto cmd = std::make_unique<RemoveCommand>(controller, row);
        undoRedoManager.executeCmd(std::move(cmd));
        model->refresh();
    } catch (std::exception& e) {
        QMessageBox::warning(this, "Error", e.what());
    }
}

void AdminWindow::updateElem() {
    QModelIndex index = trenchView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Error", "No item selected");
        return;
    }
    int row = index.row();
    TrenchCoat oldCoat = controller.getTrenchCoat(row);
    QWidget* updateWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(updateWidget);
    QLineEdit* sizeEdit = new QLineEdit(QString::fromStdString(oldCoat.getSize()));
    QLineEdit* colourEdit = new QLineEdit(QString::fromStdString(oldCoat.getColour()));
    QDoubleSpinBox* priceEdit = new QDoubleSpinBox();
    priceEdit->setMaximum(100000);
    priceEdit->setValue(oldCoat.getPrice());
    QSpinBox* quantityEdit = new QSpinBox();
    quantityEdit->setMaximum(100000);
    quantityEdit->setValue(oldCoat.getQuantity());
    QLineEdit* linkEdit = new QLineEdit(QString::fromStdString(oldCoat.getPhotoLink()));
    QPushButton* submit = new QPushButton("Submit");
    layout->addWidget(new QLabel("Size:"));
    layout->addWidget(sizeEdit);
    layout->addWidget(new QLabel("Colour:"));
    layout->addWidget(colourEdit);
    layout->addWidget(new QLabel("Price:"));
    layout->addWidget(priceEdit);
    layout->addWidget(new QLabel("Quantity:"));
    layout->addWidget(quantityEdit);
    layout->addWidget(new QLabel("Photo Link:"));
    layout->addWidget(linkEdit);
    layout->addWidget(submit);
    updateWidget->setLayout(layout);
    updateWidget->setWindowTitle("Update Trench Coat");
    updateWidget->setAttribute(Qt::WA_DeleteOnClose);
    updateWidget->show();

    connect(submit, &QPushButton::clicked, [=]() {
        std::string size = sizeEdit->text().toStdString();
        std::string colour = colourEdit->text().toStdString();
        double price = priceEdit->value();
        int quantity = quantityEdit->value();
        std::string link = linkEdit->text().toStdString();
        try {
            TrenchCoat newCoat(size, colour, price, quantity, link);
            auto cmd = std::make_unique<UpdateCommand>(controller, row, newCoat);
            undoRedoManager.executeCmd(std::move(cmd));
            model->refresh();
            updateWidget->close();
        } catch (std::exception& e) {
            QMessageBox::warning(this, "Error", e.what());
        }
    });
}
