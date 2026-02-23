#include "CartTableModel.h"

CartTableModel::CartTableModel(std::vector<TrenchCoat>& cart, QObject* parent)
    : QAbstractTableModel(parent), cart(cart) {}

int CartTableModel::rowCount(const QModelIndex& /*parent*/) const {
    return static_cast<int>(cart.size());
}

int CartTableModel::columnCount(const QModelIndex& /*parent*/) const {
    return 5;
}

QVariant CartTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) return QVariant();
    const TrenchCoat& coat = cart[index.row()];
    switch (index.column()) {
    case 0: return QString::fromStdString(coat.getSize());
    case 1: return QString::fromStdString(coat.getColour());
    case 2: return coat.getPrice();
    case 3: return coat.getQuantity();
    case 4: return QString::fromStdString(coat.getPhotoLink());
    default: return QVariant();
    }
}

QVariant CartTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) return QVariant();
    if (orientation == Qt::Horizontal) {
        switch (section) {
        case 0: return "Size";
        case 1: return "Colour";
        case 2: return "Price";
        case 3: return "Quantity";
        case 4: return "PhotoLink";
        default: return QVariant();
        }
    }
    return QVariant();
}

void CartTableModel::refresh() {
    beginResetModel();
    endResetModel();
}
