#pragma once
#include "EntityItem.h"
#include "domain/ArcEntity.h"
#include <QPainter>

namespace cad {

class ArcItem final : public EntityItem {
public:
    explicit ArcItem(std::shared_ptr<ArcEntity> entity, QGraphicsItem* parent = nullptr)
        : EntityItem(std::move(entity), parent)
    {}

    [[nodiscard]] QRectF boundingRect() const override {
        return m_entity->boundingRect();
    }

    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override {
        const auto& arc = static_cast<const ArcEntity&>(*m_entity);
        painter->setPen(activePen());
        painter->setBrush(Qt::NoBrush);

        const QRectF rect(arc.center().x() - arc.radius(),
                          arc.center().y() - arc.radius(),
                          arc.radius() * 2.0, arc.radius() * 2.0);

        // QPainter::drawArc uses 1/16th-degree units, counter-clockwise from 3 o'clock.
        // Our angles are standard math angles (CCW from +X), same convention — no flip needed
        // because the scene uses Y-down which inverts CCW to CW visually; using -startAngle
        // compensates so arcs appear as expected.
        const int startAngle = static_cast<int>(-arc.startAngle() * 16.0);
        const int spanAngle  = static_cast<int>(-arc.spanAngle()  * 16.0);
        painter->drawArc(rect, startAngle, spanAngle);
    }
};

} // namespace cad
