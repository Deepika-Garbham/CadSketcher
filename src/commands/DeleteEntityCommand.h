#pragma once
#include "Command.h"
#include "domain/Document.h"
#include "domain/Entity.h"
#include <memory>

namespace cad {

class DeleteEntityCommand final : public Command {
public:
    DeleteEntityCommand(Document& doc, Entity::Id id)
        : m_doc(doc), m_id(id)
    {
        // Snapshot entity before deletion so undo can restore it
        m_snapshot = m_doc.findEntity(id);
    }

    void execute() override { m_doc.removeEntity(m_id); }

    void undo() override {
        if (m_snapshot)
            m_doc.addEntity(m_snapshot->clone());
    }

    [[nodiscard]] QString description() const override {
        return QStringLiteral("Delete Entity");
    }

private:
    Document&               m_doc;
    Entity::Id              m_id;
    std::shared_ptr<Entity> m_snapshot;
};

} // namespace cad
