#pragma once
#include "Entity.h"
#include <cmath>

namespace cad {

// Angles in degrees, counter-clockwise from positive X axis (standard math convention).
class ArcEntity final : public Entity {
public:
    ArcEntity(QPointF center, double radius,
              double startAngleDeg, double endAngleDeg,
              QString layer = QStringLiteral("0"))
        : Entity(EntityType::Arc, std::move(layer))
        , m_center(center), m_radius(radius)
        , m_startAngle(startAngleDeg), m_endAngle(endAngleDeg)
    {}

    [[nodiscard]] QPointF center()     const noexcept { return m_center; }
    [[nodiscard]] double  radius()     const noexcept { return m_radius; }
    [[nodiscard]] double  startAngle() const noexcept { return m_startAngle; }
    [[nodiscard]] double  endAngle()   const noexcept { return m_endAngle; }

    void setCenter(QPointF c)    { m_center     = c; }
    void setRadius(double r)     { m_radius     = r; }
    void setStartAngle(double a) { m_startAngle = a; }
    void setEndAngle(double a)   { m_endAngle   = a; }

    [[nodiscard]] double spanAngle() const noexcept {
        double span = m_endAngle - m_startAngle;
        if (span <= 0.0) span += 360.0;
        return span;
    }

    [[nodiscard]] QPointF startPoint() const noexcept {
        const double rad = m_startAngle * M_PI / 180.0;
        return {m_center.x() + m_radius * std::cos(rad),
                m_center.y() - m_radius * std::sin(rad)}; // Y-down screen coords
    }

    [[nodiscard]] QPointF endPoint() const noexcept {
        const double rad = m_endAngle * M_PI / 180.0;
        return {m_center.x() + m_radius * std::cos(rad),
                m_center.y() - m_radius * std::sin(rad)};
    }

    [[nodiscard]] QRectF boundingRect() const override {
        return QRectF(m_center.x() - m_radius, m_center.y() - m_radius,
                      m_radius * 2.0, m_radius * 2.0)
            .adjusted(-1, -1, 1, 1);
    }

    [[nodiscard]] std::unique_ptr<Entity> clone() const override {
        return std::make_unique<ArcEntity>(*this);
    }

private:
    QPointF m_center;
    double  m_radius{1.0};
    double  m_startAngle{0.0};
    double  m_endAngle{90.0};
};

} // namespace cad
