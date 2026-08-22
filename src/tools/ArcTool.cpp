#include "ArcTool.h"
#include "domain/Document.h"
#include "domain/ArcEntity.h"
#include "commands/UndoRedoManager.h"
#include "commands/AddEntityCommand.h"
#include <cmath>
#include <QPen>

namespace cad {

static double angleToCenter(QPointF from, QPointF center) {
    return std::atan2(-(from.y() - center.y()),   // negate Y for screen coords
                      from.x() - center.x()) * 180.0 / M_PI;
}

ArcTool::ArcTool(Document& doc, UndoRedoManager& undoMgr, QObject* parent)
    : Tool(doc, undoMgr, parent)
{}

void ArcTool::activate() { reset(); }

void ArcTool::reset() {
    m_phase  = Phase::Center;
    m_center.reset();
    emit requestUpdate();
}

void ArcTool::onPress(QPointF worldPos, Qt::MouseButton btn) {
    if (btn != Qt::LeftButton) return;

    switch (m_phase) {
    case Phase::Center:
        m_center = worldPos;
        m_phase  = Phase::StartAngle;
        break;

    case Phase::StartAngle: {
        const double dx = worldPos.x() - m_center->x();
        const double dy = worldPos.y() - m_center->y();
        m_radius     = std::sqrt(dx * dx + dy * dy);
        m_startAngle = angleToCenter(worldPos, *m_center);
        m_phase      = Phase::EndAngle;
        break;
    }

    case Phase::EndAngle: {
        const double endAngle = angleToCenter(worldPos, *m_center);
        if (m_radius > 0.01) {
            auto arc = std::make_shared<ArcEntity>(
                *m_center, m_radius, m_startAngle, endAngle,
                m_doc.activeLayer());
            if (auto* layer = m_doc.findLayer(m_doc.activeLayer()))
                arc->setPen(QPen(layer->color(), 1.5, Qt::SolidLine,
                                  Qt::RoundCap, Qt::RoundJoin));
            m_undoMgr.execute(std::make_unique<AddEntityCommand>(m_doc, std::move(arc)));
        }
        reset();
        return;
    }
    }
    emit requestUpdate();
}

void ArcTool::onMove(QPointF worldPos) {
    m_currentPos = worldPos;
    emit requestUpdate();
}

void ArcTool::onKey(int key) {
    if (key == Qt::Key_Escape) reset();
}

void ArcTool::drawPreview(QPainter* painter) {
    if (!m_center) return;

    const QPen pen(QColor(255, 220, 60), 1.5, Qt::DashLine);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);

    // Center dot
    painter->setBrush(QColor(255, 220, 60, 180));
    painter->setPen(QPen(QColor(255, 220, 60), 1.0));
    painter->drawEllipse(*m_center, 3.0, 3.0);

    if (m_phase == Phase::StartAngle) {
        // Show radius line from center to cursor
        const double dx = m_currentPos.x() - m_center->x();
        const double dy = m_currentPos.y() - m_center->y();
        const double r  = std::sqrt(dx * dx + dy * dy);
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);
        if (r > 0.01)
            painter->drawEllipse(*m_center, r, r);
        painter->drawLine(*m_center, m_currentPos);
    }

    if (m_phase == Phase::EndAngle && m_radius > 0.01) {
        const double endAngle = angleToCenter(m_currentPos, *m_center);
        const QRectF rect(m_center->x() - m_radius,
                          m_center->y() - m_radius,
                          m_radius * 2.0, m_radius * 2.0);
        double span = endAngle - m_startAngle;
        if (span <= 0.0) span += 360.0;
        painter->setPen(pen);
        painter->drawArc(rect,
            static_cast<int>(-m_startAngle * 16.0),
            static_cast<int>(-span * 16.0));
        // Radius reference lines
        painter->setPen(QPen(QColor(255, 220, 60, 100), 1.0, Qt::DotLine));
        painter->drawLine(*m_center, m_currentPos);
    }
}

QString ArcTool::statusHint() const {
    switch (m_phase) {
    case Phase::Center:     return QStringLiteral("Click to set arc center");
    case Phase::StartAngle: return QStringLiteral("Click to set start angle — Esc to cancel");
    case Phase::EndAngle:   return QStringLiteral("Click to set end angle — Esc to cancel");
    }
    return {};
}

} // namespace cad
