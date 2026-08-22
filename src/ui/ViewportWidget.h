#pragma once
#include "domain/Document.h"
#include "snap/SnapEngine.h"
#include "tools/Tool.h"
#include <QGraphicsView>
#include <QGraphicsScene>
#include <memory>
#include <unordered_map>

namespace cad {

class UndoRedoManager;
class EntityItem;

class ViewportWidget : public QGraphicsView {
    Q_OBJECT
public:
    ViewportWidget(Document& doc, UndoRedoManager& undoMgr, QWidget* parent = nullptr);

    void setActiveTool(Tool* tool);
    [[nodiscard]] Tool* activeTool() const noexcept { return m_activeTool; }

    SnapEngine&       snapEngine()       noexcept { return m_snapEngine; }
    const SnapEngine& snapEngine() const noexcept { return m_snapEngine; }

    void zoomToFit();
    void zoomIn();
    void zoomOut();

signals:
    void cursorWorldPos(QPointF worldPos);
    void snapInfo(QString info);

protected:
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    void drawForeground(QPainter* painter, const QRectF& rect) override;

    void mousePressEvent(QMouseEvent* event)   override;
    void mouseMoveEvent(QMouseEvent* event)    override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event)        override;
    void keyPressEvent(QKeyEvent* event)       override;

private slots:
    void onEntityAdded(std::shared_ptr<cad::Entity> entity);
    void onEntityRemoved(cad::Entity::Id id);
    void onDocumentCleared();

private:
    void   drawGrid(QPainter* painter, const QRectF& rect);
    void   drawSnapIndicator(QPainter* painter);

    [[nodiscard]] QPointF mapToWorld(QPoint screenPos) const;
    [[nodiscard]] double  pixelsPerUnit() const;

    Document&         m_doc;
    UndoRedoManager&  m_undoMgr;
    SnapEngine        m_snapEngine;
    QGraphicsScene*   m_scene{nullptr};
    Tool*             m_activeTool{nullptr};

    // Pan state
    bool   m_panning{false};
    QPoint m_panStart;

    // Last computed snap result (drawn in foreground)
    std::optional<SnapPoint> m_currentSnap;
    QPointF                  m_cursorWorld;

    // Map from entity ID → graphics item (for O(1) removal)
    std::unordered_map<Entity::Id, EntityItem*> m_itemMap;
};

} // namespace cad
