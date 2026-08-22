#pragma once
#include "domain/Entity.h"
#include <QGraphicsItem>
#include <memory>

namespace cad {

// Base QGraphicsItem wrapper for a domain Entity.
class EntityItem : public QGraphicsItem {
public:
    explicit EntityItem(std::shared_ptr<Entity> entity, QGraphicsItem* parent = nullptr)
        : QGraphicsItem(parent), m_entity(std::move(entity))
    {
        setFlag(QGraphicsItem::ItemIsSelectable);
        setZValue(1.0);
    }

    [[nodiscard]] Entity::Id   entityId() const noexcept { return m_entity->id(); }
    [[nodiscard]] const Entity& entity()  const noexcept { return *m_entity; }

protected:
    [[nodiscard]] QPen activePen() const {
        QPen pen = m_entity->pen();
        if (isSelected()) {
            pen.setColor(QColor(64, 200, 255));
            pen.setWidthF(pen.widthF() + 0.5);
        }
        return pen;
    }

    std::shared_ptr<Entity> m_entity;
};

} // namespace cad
