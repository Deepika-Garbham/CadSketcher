#pragma once
#include "Tool.h"
#include <optional>

namespace cad {

// Three-click arc: center → start angle → end angle.
class ArcTool final : public Tool {
    Q_OBJECT
public:
    ArcTool(Document& doc, UndoRedoManager& undoMgr, QObject* parent = nullptr);

    void activate() override;
    void reset()    override;

    void onPress(QPointF worldPos, Qt::MouseButton btn) override;
    void onMove(QPointF worldPos)                       override;
    void onKey(int key)                                 override;

    void drawPreview(QPainter* painter) override;

    [[nodiscard]] ToolType toolType()   const override { return ToolType::Arc; }
    [[nodiscard]] QCursor  cursor()     const override { return Qt::CrossCursor; }
    [[nodiscard]] QString  statusHint() const override;

private:
    enum class Phase { Center, StartAngle, EndAngle };
    Phase                  m_phase{Phase::Center};
    std::optional<QPointF> m_center;
    double                 m_radius{0.0};
    double                 m_startAngle{0.0};
    QPointF                m_currentPos;
};

} // namespace cad
