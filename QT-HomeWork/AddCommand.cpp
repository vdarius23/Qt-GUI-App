#include "AddCommand.h"

AddCommand::AddCommand(TrenchCoatController& ctrl, const std::string& size, const std::string& colour, double price, int quantity, const std::string& photoLink)
    : controller(ctrl), size(size), colour(colour), price(price), quantity(quantity), photoLink(photoLink) {}

void AddCommand::execute() {
    controller.addTrenchCoat(size, colour, price, quantity, photoLink);
}

void AddCommand::undo() {
    int idx = controller.findTrenchCoat(size, colour);
    if (idx != -1) {
        controller.removeTrenchCoat(idx);
    }
}
