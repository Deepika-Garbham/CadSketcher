#include "UndoRedoManager.h"

namespace cad {

UndoRedoManager::UndoRedoManager(QObject* parent) : QObject(parent) {}

void UndoRedoManager::execute(std::unique_ptr<Command> cmd) {
    cmd->execute();
    m_redoStack.clear();
    m_undoStack.push_back(std::move(cmd));
    if (m_undoStack.size() > kMaxHistory)
        m_undoStack.erase(m_undoStack.begin());
    emit stackChanged();
}

void UndoRedoManager::undo() {
    if (!canUndo()) return;
    auto cmd = std::move(m_undoStack.back());
    m_undoStack.pop_back();
    cmd->undo();
    m_redoStack.push_back(std::move(cmd));
    emit stackChanged();
}

void UndoRedoManager::redo() {
    if (!canRedo()) return;
    auto cmd = std::move(m_redoStack.back());
    m_redoStack.pop_back();
    cmd->execute();
    m_undoStack.push_back(std::move(cmd));
    emit stackChanged();
}

QString UndoRedoManager::undoDescription() const {
    return canUndo() ? m_undoStack.back()->description() : QString{};
}

QString UndoRedoManager::redoDescription() const {
    return canRedo() ? m_redoStack.back()->description() : QString{};
}

void UndoRedoManager::clear() {
    m_undoStack.clear();
    m_redoStack.clear();
    emit stackChanged();
}

} // namespace cad
