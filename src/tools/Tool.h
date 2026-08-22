#pragma once
#include <QObject>
#include <QCursor>
#include <QPointF>
#include <QPainter>

namespace cad {

class Document;
class UndoRedoManager;

enum class ToolType { Select, Line, Circle, Arc };

// Abstract base for all interactive drawing/selection tools.
// The ViewportWidget calls onPress/onMove/onRelease with already-snapped world coordinates.
// drawPreview() is invoked from ViewportWidget::drawForeground() — painter is in scene coords.
class Tool : public QObject {
    Q_OBJECT
public:
    Tool(Document& doc, UndoRedoManager& undoMgr, QObject* parent = nullptr)
        : QObject(parent), m_doc(doc), m_undoMgr(undoMgr)
    {}

    virtual ~Tool() = default;

    virtual void activate()   {}
    virtual void deactivate() { reset(); }
    virtual void reset()      {}

    virtual void onPress(QPointF worldPos, Qt::MouseButton btn)   = 0;
    virtual void onMove(QPointF worldPos)                         = 0;
    virtual void onRelease(QPointF worldPos, Qt::MouseButton btn) {}
    virtual void onKey(int key)                                   {}

    virtual void drawPreview(QPainter* painter) {}

    [[nodiscard]] virtual ToolType toolType()   const = 0;
    [[nodiscard]] virtual QCursor  cursor()     const { return Qt::ArrowCursor; }
    [[nodiscard]] virtual QString  statusHint() const { return {}; }

signals:
    void requestUpdate();

protected:
    Document&         m_doc;
    UndoRedoManager&  m_undoMgr;
};

} // namespace cad
