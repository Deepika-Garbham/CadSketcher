#pragma once
#include <QString>
#include <QColor>

namespace cad {

class Layer {
public:
    explicit Layer(QString name, QColor color = QColor(220, 220, 220))
        : m_name(std::move(name)), m_color(color)
    {}

    [[nodiscard]] const QString& name()      const noexcept { return m_name; }
    [[nodiscard]] QColor         color()     const noexcept { return m_color; }
    [[nodiscard]] bool           isVisible() const noexcept { return m_visible; }
    [[nodiscard]] bool           isLocked()  const noexcept { return m_locked; }

    void setColor(QColor c)    { m_color   = c; }
    void setVisible(bool v)    { m_visible = v; }
    void setLocked(bool l)     { m_locked  = l; }

private:
    QString m_name;
    QColor  m_color{220, 220, 220};
    bool    m_visible{true};
    bool    m_locked{false};
};

} // namespace cad
