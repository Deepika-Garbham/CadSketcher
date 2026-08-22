#pragma once
#include "Entity.h"

namespace cad {

class CircleEntity final : public Entity {
public:
    CircleEntity(QPointF center, double radius, QString layer = QStringLiteral("0"))
        : Entity(EntityType::Circle, std::move(layer))
        , m_center(center), m_radius(radius)
    {}

    [[nodiscard]] QPointF center() const noexcept { return m_center; }
    [[nodiscard]] double  radius() const noexcept { return m_radius; }

    void setCenter(QPointF c) { m_center = c; }
    void setRadius(double r)  { m_radius = r; }

    [[nodiscard]] QRectF boundingRect() const override {
        return QRectF(m_center.x() - m_radius, m_center.y() - m_radius,
                      m_radius * 2.0, m_radius * 2.0)
            .adjusted(-1, -1, 1, 1);
    }

    [[nodiscard]] std::unique_ptr<Entity> clone() const override {
        return std::make_unique<CircleEntity>(*this);
    }

private:
    QPointF m_center;
    double  m_radius{1.0};
};

} // namespace cad
