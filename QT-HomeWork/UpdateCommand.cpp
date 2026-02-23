#include "UpdateCommand.h"

UpdateCommand::UpdateCommand(TrenchCoatController& ctrl, int idx, const TrenchCoat& newC)
    : controller(ctrl), index(idx), newCoat(newC) {
    oldCoat = controller.getTrenchCoat(index);
}

void UpdateCommand::execute() {
    controller.updateTrenchCoat(index, newCoat.getSize(), newCoat.getColour(), newCoat.getPrice(), newCoat.getQuantity(), newCoat.getPhotoLink());
}

void UpdateCommand::undo() {
    controller.updateTrenchCoat(index, oldCoat.getSize(), oldCoat.getColour(), oldCoat.getPrice(), oldCoat.getQuantity(), oldCoat.getPhotoLink());
}