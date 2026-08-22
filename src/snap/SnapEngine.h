#pragma once
#include <QPointF>
#include <optional>

namespace cad {

class Document;

enum class SnapType { Grid, Endpoint, Midpoint, Center };

struct SnapPoint {
    QPointF  point;
    SnapType type;
};

struct SnapSettings {
    bool   gridEnabled{true};
    bool   endpointEnabled{true};
    bool   midpointEnabled{true};
    bool   centerEnabled{true};
    double gridSize{10.0};
    double snapPixelRadius{14.0}; // screen-space radius that triggers a snap
};

class SnapEngine {
public:
    explicit SnapEngine(const Document& doc);

    // Returns the best snap candidate for worldPos given current zoom (pixelsPerUnit).
    [[nodiscard]] std::optional<SnapPoint> snap(QPointF worldPos,
                                                double pixelsPerUnit) const;

    SnapSettings&       settings()       noexcept { return m_settings; }
    const SnapSettings& settings() const noexcept { return m_settings; }

private:
    [[nodiscard]] std::optional<SnapPoint> snapToGrid(QPointF pos) const;
    [[nodiscard]] std::optional<SnapPoint> snapToEntities(QPointF pos,
                                                          double worldRadius) const;

    const Document& m_doc;
    SnapSettings    m_settings;
};

} // namespace cad
