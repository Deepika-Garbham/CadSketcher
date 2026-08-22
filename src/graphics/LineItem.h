#pragma once
#include "EntityItem.h"
#include "domain/LineEntity.h"
#include <QPainter>
#include <QPainterPath>
#include <QPainterPathStroker>

namespace cad {

class LineItem final : public EntityItem {
public:
    explicit LineItem(std::shared_ptr<LineEntity> entity, QGraphicsItem* parent = nullptr)
        : EntityItem(std::move(entity), parent)
    {}

    [[nodiscard]] QRectF boundingRect() const override {
        return m_entity->boundingRect();
    }

    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override {
        const auto& line = static_cast<const LineEntity&>(*m_entity);
        painter->setPen(activePen());
        painter->drawLine(line.start(), line.end());
    }

    // Wider hit area than the visual line for easier selection
    [[nodiscard]] QPainterPath shape() const override {
        const auto& line = static_cast<const LineEntity&>(*m_entity);
        QPainterPath path;
        path.moveTo(line.start());
        path.lineTo(line.end());
        QPainterPathStroker stroker;
        stroker.setWidth(8.0);
        return stroker.createStroke(path);
    }
};

} // namespace cad
