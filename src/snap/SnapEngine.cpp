#include "SnapEngine.h"
#include "domain/Document.h"
#include "domain/LineEntity.h"
#include "domain/CircleEntity.h"
#include "domain/ArcEntity.h"
#include <cmath>
#include <limits>

namespace cad {

SnapEngine::SnapEngine(const Document& doc) : m_doc(doc) {}

std::optional<SnapPoint> SnapEngine::snap(QPointF worldPos, double pixelsPerUnit) const {
    const double worldRadius = m_settings.snapPixelRadius / pixelsPerUnit;

    // Entity snaps take priority over grid
    if (auto ep = snapToEntities(worldPos, worldRadius))
        return ep;

    if (m_settings.gridEnabled)
        return snapToGrid(worldPos);

    return std::nullopt;
}

std::optional<SnapPoint> SnapEngine::snapToGrid(QPointF pos) const {
    const double g = m_settings.gridSize;
    return SnapPoint{
        QPointF{std::round(pos.x() / g) * g,
                std::round(pos.y() / g) * g},
        SnapType::Grid
    };
}

std::optional<SnapPoint> SnapEngine::snapToEntities(QPointF pos, double worldRadius) const {
    std::optional<SnapPoint> best;
    double bestDist = worldRadius;

    auto trySnap = [&](QPointF candidate, SnapType snapType) {
        const double dx   = candidate.x() - pos.x();
        const double dy   = candidate.y() - pos.y();
        const double dist = std::sqrt(dx * dx + dy * dy);
        if (dist < bestDist) {
            bestDist = dist;
            best     = SnapPoint{candidate, snapType};
        }
    };

    for (const auto& entity : m_doc.entities()) {
        switch (entity->type()) {

        case EntityType::Line: {
            const auto& line = static_cast<const LineEntity&>(*entity);
            if (m_settings.endpointEnabled) {
                trySnap(line.start(), SnapType::Endpoint);
                trySnap(line.end(),   SnapType::Endpoint);
            }
            if (m_settings.midpointEnabled)
                trySnap(line.midpoint(), SnapType::Midpoint);
            break;
        }

        case EntityType::Circle: {
            const auto& circle = static_cast<const CircleEntity&>(*entity);
            if (m_settings.centerEnabled)
                trySnap(circle.center(), SnapType::Center);
            break;
        }

        case EntityType::Arc: {
            const auto& arc = static_cast<const ArcEntity&>(*entity);
            if (m_settings.centerEnabled)
                trySnap(arc.center(), SnapType::Center);
            if (m_settings.endpointEnabled) {
                trySnap(arc.startPoint(), SnapType::Endpoint);
                trySnap(arc.endPoint(),   SnapType::Endpoint);
            }
            break;
        }
        }
    }

    return best;
}

} // namespace cad
