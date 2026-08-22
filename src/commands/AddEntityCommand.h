#pragma once
#include "Command.h"
#include "domain/Document.h"
#include "domain/Entity.h"
#include <memory>

namespace cad {

class AddEntityCommand final : public Command {
public:
    AddEntityCommand(Document& doc, std::shared_ptr<Entity> entity)
        : m_doc(doc), m_entity(std::move(entity))
    {}

    void execute() override { m_doc.addEntity(m_entity); }
    void undo()    override { m_doc.removeEntity(m_entity->id()); }

    [[nodiscard]] QString description() const override {
        return QStringLiteral("Add Entity");
    }

private:
    Document&               m_doc;
    std::shared_ptr<Entity> m_entity;
};

} // namespace cad
