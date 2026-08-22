#pragma once
#include "EntityItem.h"
#include "domain/CircleEntity.h"
#include <QPainter>
#include <QPainterPath>
#include <QPainterPathStroker>

namespace cad {

class CircleItem final : public EntityItem {
public:
    explicit CircleItem(std::shared_ptr<CircleEntity> entity, QGraphicsItem* parent = nullptr)
        : EntityItem(std::move(entity), parent)
    {}

    [[nodiscard]] QRectF boundingRect() const override {
        return m_entity->boundingRect();
    }

    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override {
        const auto& circle = static_cast<const CircleEntity&>(*m_entity);
        painter->setPen(activePen());
        painter->setBrush(Qt::NoBrush);
        painter->drawEllipse(circle.center(), circle.radius(), circle.radius());
    }

    [[nodiscard]] QPainterPath shape() const override {
        const auto& circle = static_cast<const CircleEntity&>(*m_entity);
        QPainterPath ring;
        ring.addEllipse(circle.center(), circle.radius(), circle.radius());
        QPainterPathStroker stroker;
        stroker.setWidth(8.0);
        return stroker.createStroke(ring);
    }
};

} // namespace cad
