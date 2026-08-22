#pragma once
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QPen>
#include <atomic>
#include <cstdint>
#include <memory>

namespace cad {

enum class EntityType { Line, Circle, Arc };

class Entity {
public:
    using Id = std::uint64_t;

    virtual ~Entity() = default;

    [[nodiscard]] Id          id()         const noexcept { return m_id; }
    [[nodiscard]] EntityType  type()       const noexcept { return m_type; }
    [[nodiscard]] const QString& layer()  const noexcept { return m_layer; }
    [[nodiscard]] const QPen& pen()        const noexcept { return m_pen; }
    [[nodiscard]] bool        isSelected() const noexcept { return m_selected; }

    void setLayer(QString l)    { m_layer    = std::move(l); }
    void setPen(QPen p)         { m_pen      = std::move(p); }
    void setSelected(bool s)    { m_selected = s; }

    [[nodiscard]] virtual QRectF               boundingRect() const = 0;
    [[nodiscard]] virtual std::unique_ptr<Entity> clone()    const = 0;

protected:
    explicit Entity(EntityType type, QString layer = QStringLiteral("0"))
        : m_id(s_nextId++), m_type(type), m_layer(std::move(layer))
    {}

    // Clone constructor keeps layer/pen but assigns a new id
    Entity(const Entity& o)
        : m_id(s_nextId++), m_type(o.m_type), m_layer(o.m_layer), m_pen(o.m_pen)
    {}

private:
    inline static std::atomic<Id> s_nextId{1};

    Id          m_id;
    EntityType  m_type;
    QString     m_layer{QStringLiteral("0")};
    QPen        m_pen{QColor(220, 220, 220), 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin};
    bool        m_selected{false};
};

} // namespace cad
