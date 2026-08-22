#include "SelectTool.h"
#include "domain/Document.h"
#include "commands/UndoRedoManager.h"
#include "commands/DeleteEntityCommand.h"
#include <QPen>
#include <QBrush>

namespace cad {

SelectTool::SelectTool(Document& doc, UndoRedoManager& undoMgr, QObject* parent)
    : Tool(doc, undoMgr, parent)
{}

void SelectTool::activate() { reset(); }

void SelectTool::reset() {
    m_dragging = false;
    m_dragStart.reset();
    emit requestUpdate();
}

void SelectTool::onPress(QPointF worldPos, Qt::MouseButton btn) {
    if (btn != Qt::LeftButton) return;
    m_dragStart   = worldPos;
    m_dragCurrent = worldPos;
    m_dragging    = true;
    emit requestUpdate();
}

void SelectTool::onMove(QPointF worldPos) {
    m_dragCurrent = worldPos;
    if (m_dragging) emit requestUpdate();
}

void SelectTool::onRelease(QPointF worldPos, Qt::MouseButton btn) {
    if (btn != Qt::LeftButton || !m_dragging) return;

    m_dragging = false;

    const QRectF selRect = QRectF(*m_dragStart, worldPos).normalized();
    // Selection logic is handled by the ViewportWidget via QGraphicsScene.
    // This tool signals the rubber-band rect which the viewport applies.
    emit requestUpdate();
}

void SelectTool::onKey(int key) {
    if (key == Qt::Key_Delete || key == Qt::Key_Backspace) {
        // Collect selected entity IDs from document and delete them
        for (const auto& entity : m_doc.entities()) {
            if (entity->isSelected()) {
                emit deleteRequested(entity->id());
            }
        }
    }
    if (key == Qt::Key_Escape) {
        for (const auto& entity : m_doc.entities())
            entity->setSelected(false);
        emit requestUpdate();
    }
}

void SelectTool::drawPreview(QPainter* painter) {
    if (!m_dragging || !m_dragStart) return;

    const QRectF rect = QRectF(*m_dragStart, m_dragCurrent).normalized();
    painter->setPen(QPen(QColor(64, 180, 255), 1.0, Qt::DashLine));
    painter->setBrush(QColor(64, 180, 255, 30));
    painter->drawRect(rect);
}

QString SelectTool::statusHint() const {
    return QStringLiteral("Click to select — drag for rubber-band — Delete to remove");
}

} // namespace cad
