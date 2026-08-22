#include "CircleTool.h"
#include "domain/Document.h"
#include "domain/CircleEntity.h"
#include "commands/UndoRedoManager.h"
#include "commands/AddEntityCommand.h"
#include <cmath>
#include <QPen>

namespace cad {

CircleTool::CircleTool(Document& doc, UndoRedoManager& undoMgr, QObject* parent)
    : Tool(doc, undoMgr, parent)
{}

void CircleTool::activate() { reset(); }

void CircleTool::reset() {
    m_center.reset();
    emit requestUpdate();
}

void CircleTool::onPress(QPointF worldPos, Qt::MouseButton btn) {
    if (btn != Qt::LeftButton) return;

    if (!m_center) {
        m_center = worldPos;
    } else {
        const double dx     = worldPos.x() - m_center->x();
        const double dy     = worldPos.y() - m_center->y();
        const double radius = std::sqrt(dx * dx + dy * dy);

        if (radius > 0.01) {
            auto circle = std::make_shared<CircleEntity>(*m_center, radius,
                                                          m_doc.activeLayer());
            if (auto* layer = m_doc.findLayer(m_doc.activeLayer()))
                circle->setPen(QPen(layer->color(), 1.5, Qt::SolidLine,
                                     Qt::RoundCap, Qt::RoundJoin));

            m_undoMgr.execute(std::make_unique<AddEntityCommand>(m_doc, std::move(circle)));
        }
        reset();
    }
    emit requestUpdate();
}

void CircleTool::onMove(QPointF worldPos) {
    m_currentPos = worldPos;
    emit requestUpdate();
}

void CircleTool::onKey(int key) {
    if (key == Qt::Key_Escape) reset();
}

void CircleTool::drawPreview(QPainter* painter) {
    if (!m_center) return;

    const double dx     = m_currentPos.x() - m_center->x();
    const double dy     = m_currentPos.y() - m_center->y();
    const double radius = std::sqrt(dx * dx + dy * dy);

    QPen pen(QColor(255, 220, 60), 1.5, Qt::DashLine);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);

    if (radius > 0.01)
        painter->drawEllipse(*m_center, radius, radius);

    // Center mark
    painter->setBrush(QColor(255, 220, 60, 180));
    painter->setPen(QPen(QColor(255, 220, 60), 1.0));
    painter->drawEllipse(*m_center, 3.0, 3.0);
}

QString CircleTool::statusHint() const {
    return m_center
        ? QStringLiteral("Click to set radius — Esc to cancel")
        : QStringLiteral("Click to set circle center");
}

} // namespace cad
