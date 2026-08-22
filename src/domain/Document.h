#pragma once
#include "Entity.h"
#include "Layer.h"
#include <QObject>
#include <memory>
#include <vector>
#include <algorithm>
#include <ranges>

namespace cad {

class Document : public QObject {
    Q_OBJECT
public:
    explicit Document(QObject* parent = nullptr);

    // --- Entity API ---
    void addEntity(std::shared_ptr<Entity> entity);
    void removeEntity(Entity::Id id);
    [[nodiscard]] std::shared_ptr<Entity> findEntity(Entity::Id id) const;
    [[nodiscard]] const std::vector<std::shared_ptr<Entity>>& entities() const noexcept {
        return m_entities;
    }

    // --- Layer API ---
    void addLayer(Layer layer);
    void removeLayer(const QString& name);
    [[nodiscard]] Layer*       findLayer(const QString& name);
    [[nodiscard]] const std::vector<Layer>& layers() const noexcept { return m_layers; }

    [[nodiscard]] const QString& activeLayer() const noexcept { return m_activeLayer; }
    void setActiveLayer(QString name) { m_activeLayer = std::move(name); }

    // --- Document state ---
    void clear();
    [[nodiscard]] bool isModified() const noexcept { return m_modified; }
    void setModified(bool m) { m_modified = m; }

signals:
    void entityAdded(std::shared_ptr<cad::Entity> entity);
    void entityRemoved(cad::Entity::Id id);
    void layerChanged();
    void documentCleared();

private:
    std::vector<std::shared_ptr<Entity>> m_entities;
    std::vector<Layer>                   m_layers;
    QString                              m_activeLayer{QStringLiteral("0")};
    bool                                 m_modified{false};
};

} // namespace cad
