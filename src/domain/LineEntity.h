#pragma once
#include "Entity.h"
#include <cmath>

namespace cad {

class LineEntity final : public Entity {
public:
    LineEntity(QPointF start, QPointF end, QString layer = QStringLiteral("0"))
        : Entity(EntityType::Line, std::move(layer))
        , m_start(start), m_end(end)
    {}

    [[nodiscard]] QPointF start()    const noexcept { return m_start; }
    [[nodiscard]] QPointF end()      const noexcept { return m_end; }

    void setStart(QPointF p) { m_start = p; }
    void setEnd(QPointF p)   { m_end   = p; }

    [[nodiscard]] QPointF midpoint() const noexcept {
        return {(m_start.x() + m_end.x()) * 0.5,
                (m_start.y() + m_end.y()) * 0.5};
    }

    [[nodiscard]] double length() const noexcept {
        const double dx = m_end.x() - m_start.x();
        const double dy = m_end.y() - m_start.y();
        return std::sqrt(dx * dx + dy * dy);
    }

    [[nodiscard]] QRectF boundingRect() const override {
        constexpr double kMargin = 0.5;
        return QRectF(m_start, m_end)
            .normalized()
            .adjusted(-kMargin, -kMargin, kMargin, kMargin);
    }

    [[nodiscard]] std::unique_ptr<Entity> clone() const override {
        return std::make_unique<LineEntity>(*this);
    }

private:
    QPointF m_start, m_end;
};

} // namespace cad
