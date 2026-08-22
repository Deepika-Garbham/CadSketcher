#pragma once
#include "Tool.h"
#include "domain/Entity.h"
#include <optional>
#include <QRectF>

namespace cad {

// Rubber-band selection + Delete key support.
class SelectTool final : public Tool {
    Q_OBJECT
public:
    SelectTool(Document& doc, UndoRedoManager& undoMgr, QObject* parent = nullptr);

    void activate() override;
    void reset()    override;

    void onPress(QPointF worldPos, Qt::MouseButton btn) override;
    void onMove(QPointF worldPos)                       override;
    void onRelease(QPointF worldPos, Qt::MouseButton btn) override;
    void onKey(int key)                                 override;

    void drawPreview(QPainter* painter) override;

    [[nodiscard]] ToolType toolType()   const override { return ToolType::Select; }
    [[nodiscard]] QCursor  cursor()     const override { return Qt::ArrowCursor; }
    [[nodiscard]] QString  statusHint() const override;

signals:
    void deleteRequested(cad::Entity::Id id);

private:
    bool                   m_dragging{false};
    std::optional<QPointF> m_dragStart;
    QPointF                m_dragCurrent;
};

} // namespace cad
