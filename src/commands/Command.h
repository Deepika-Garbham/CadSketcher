#pragma once
#include <QString>

namespace cad {

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo()    = 0;
    [[nodiscard]] virtual QString description() const = 0;
};

} // namespace cad
