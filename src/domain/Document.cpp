#include "Document.h"

namespace cad {

Document::Document(QObject* parent) : QObject(parent) {
    m_layers.emplace_back(QStringLiteral("0"), QColor(220, 220, 220));
}

void Document::addEntity(std::shared_ptr<Entity> entity) {
    if (!entity) return;
    entity->setLayer(m_activeLayer);
    m_entities.push_back(entity);
    m_modified = true;
    emit entityAdded(entity);
}

void Document::removeEntity(Entity::Id id) {
    auto it = std::ranges::find_if(m_entities,
        [id](const auto& e) { return e->id() == id; });
    if (it != m_entities.end()) {
        m_entities.erase(it);
        m_modified = true;
        emit entityRemoved(id);
    }
}

std::shared_ptr<Entity> Document::findEntity(Entity::Id id) const {
    auto it = std::ranges::find_if(m_entities,
        [id](const auto& e) { return e->id() == id; });
    return (it != m_entities.end()) ? *it : nullptr;
}

void Document::addLayer(Layer layer) {
    auto it = std::ranges::find_if(m_layers,
        [&layer](const Layer& l) { return l.name() == layer.name(); });
    if (it == m_layers.end()) {
        m_layers.push_back(std::move(layer));
        emit layerChanged();
    }
}

void Document::removeLayer(const QString& name) {
    if (name == QLatin1String("0")) return; // default layer is permanent
    auto it = std::ranges::find_if(m_layers,
        [&name](const Layer& l) { return l.name() == name; });
    if (it != m_layers.end()) {
        m_layers.erase(it);
        emit layerChanged();
    }
}

Layer* Document::findLayer(const QString& name) {
    auto it = std::ranges::find_if(m_layers,
        [&name](const Layer& l) { return l.name() == name; });
    return (it != m_layers.end()) ? &(*it) : nullptr;
}

void Document::clear() {
    m_entities.clear();
    m_modified = false;
    emit documentCleared();
}

} // namespace cad
