#pragma once
#include "Tool.h"
#include <optional>

namespace cad {

// Two-click circle: first click = center, second click = radius point.
class CircleTool final : public Tool {
    Q_OBJECT
public:
    CircleTool(Document& doc, UndoRedoManager& undoMgr, QObject* parent = nullptr);

    void activate() override;
    void reset()    override;

    void onPress(QPointF worldPos, Qt::MouseButton btn) override;
    void onMove(QPointF worldPos)                       override;
    void onKey(int key)                                 override;

    void drawPreview(QPainter* painter) override;

    [[nodiscard]] ToolType toolType()   const override { return ToolType::Circle; }
    [[nodiscard]] QCursor  cursor()     const override { return Qt::CrossCursor; }
    [[nodiscard]] QString  statusHint() const override;

private:
    std::optional<QPointF> m_center;
    QPointF                m_currentPos;
};

} // namespace cad
