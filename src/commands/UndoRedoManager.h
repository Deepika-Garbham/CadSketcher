#pragma once
#include "Command.h"
#include <QObject>
#include <memory>
#include <vector>

namespace cad {

class UndoRedoManager : public QObject {
    Q_OBJECT
public:
    explicit UndoRedoManager(QObject* parent = nullptr);

    void execute(std::unique_ptr<Command> cmd);
    void undo();
    void redo();

    [[nodiscard]] bool    canUndo()          const noexcept { return !m_undoStack.empty(); }
    [[nodiscard]] bool    canRedo()          const noexcept { return !m_redoStack.empty(); }
    [[nodiscard]] QString undoDescription()  const;
    [[nodiscard]] QString redoDescription()  const;

    void clear();

signals:
    void stackChanged();

private:
    static constexpr std::size_t kMaxHistory{100};

    std::vector<std::unique_ptr<Command>> m_undoStack;
    std::vector<std::unique_ptr<Command>> m_redoStack;
};

} // namespace cad
