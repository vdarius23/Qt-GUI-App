#include "UndoRedoManager.h"

void UndoRedoManager::executeCmd(std::unique_ptr<ICommand> cmd) {
    cmd->execute();
    undoStack.push(std::move(cmd));
    while (!redoStack.empty()) redoStack.pop();
}

void UndoRedoManager::undo() {
    if (undoStack.empty()) return;
    auto cmd = std::move(undoStack.top());
    undoStack.pop();
    cmd->undo();
    redoStack.push(std::move(cmd));
}

void UndoRedoManager::redo() {
    if (redoStack.empty()) return;
    auto cmd = std::move(redoStack.top());
    redoStack.pop();
    cmd->execute();
    undoStack.push(std::move(cmd));
}

bool UndoRedoManager::canUndo() const {
    return !undoStack.empty();
}

bool UndoRedoManager::canRedo() const {
    return !redoStack.empty();
}
