#include "LineTool.h"
#include "domain/Document.h"
#include "domain/LineEntity.h"
#include "commands/UndoRedoManager.h"
#include "commands/AddEntityCommand.h"
#include <QPen>

namespace cad {

LineTool::LineTool(Document& doc, UndoRedoManager& undoMgr, QObject* parent)
    : Tool(doc, undoMgr, parent)
{}

void LineTool::activate() {
    reset();
}

void LineTool::reset() {
    m_firstPoint.reset();
    emit requestUpdate();
}

void LineTool::onPress(QPointF worldPos, Qt::MouseButton btn) {
    if (btn != Qt::LeftButton) return;

    if (!m_firstPoint) {
        m_firstPoint = worldPos;
    } else {
        // Commit the line via the command pattern
        auto line = std::make_shared<LineEntity>(*m_firstPoint, worldPos,
                                                  m_doc.activeLayer());
        // Inherit active layer color for the pen
        if (auto* layer = m_doc.findLayer(m_doc.activeLayer()))
            line->setPen(QPen(layer->color(), 1.5, Qt::SolidLine,
                               Qt::RoundCap, Qt::RoundJoin));

        m_undoMgr.execute(std::make_unique<AddEntityCommand>(m_doc, std::move(line)));

        // Stay in line mode with the endpoint as new start (chain drawing)
        m_firstPoint = worldPos;
    }
    emit requestUpdate();
}

void LineTool::onMove(QPointF worldPos) {
    m_currentPos = worldPos;
    emit requestUpdate();
}

void LineTool::onKey(int key) {
    if (key == Qt::Key_Escape)
        reset();
}

void LineTool::drawPreview(QPainter* painter) {
    if (!m_firstPoint) return;

    QPen pen(QColor(255, 220, 60), 1.5, Qt::DashLine);
    painter->setPen(pen);
    painter->drawLine(*m_firstPoint, m_currentPos);

    // Draw start point indicator
    painter->setPen(QPen(QColor(255, 220, 60), 1.0));
    painter->setBrush(QColor(255, 220, 60, 180));
    painter->drawEllipse(*m_firstPoint, 3.0, 3.0);
}

QString LineTool::statusHint() const {
    return m_firstPoint
        ? QStringLiteral("Click to set end point — Esc to cancel")
        : QStringLiteral("Click to set start point");
}

} // namespace cad
