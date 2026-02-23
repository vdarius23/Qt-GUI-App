#include "RemoveCommand.h"

RemoveCommand::RemoveCommand(TrenchCoatController& ctrl, int idx)
    : controller(ctrl), index(idx) {
    removedCoat = controller.getTrenchCoat(index);
}

void RemoveCommand::execute() {
    controller.removeTrenchCoat(index);
}

void RemoveCommand::undo() {
    controller.addTrenchCoat(removedCoat.getSize(), removedCoat.getColour(), removedCoat.getPrice(),
                            removedCoat.getQuantity(), removedCoat.getPhotoLink());
}
