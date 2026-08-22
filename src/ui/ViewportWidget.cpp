#include "ViewportWidget.h"
#include "domain/LineEntity.h"
#include "domain/CircleEntity.h"
#include "domain/ArcEntity.h"
#include "graphics/LineItem.h"
#include "graphics/CircleItem.h"
#include "graphics/ArcItem.h"
#include "tools/SelectTool.h"
#include "commands/UndoRedoManager.h"
#include "commands/DeleteEntityCommand.h"
#include <QMouseEvent>
#include <QWheelEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QApplication>
#include <cmath>

namespace cad {

static constexpr double kMinZoom  = 0.01;
static constexpr double kMaxZoom  = 500.0;
static constexpr double kZoomStep = 1.15;

ViewportWidget::ViewportWidget(Document& doc, UndoRedoManager& undoMgr, QWidget* parent)
    : QGraphicsView(parent), m_doc(doc), m_undoMgr(undoMgr), m_snapEngine(doc)
{
    m_scene = new QGraphicsScene(this);
    m_scene->setSceneRect(-100000, -100000, 200000, 200000);
    setScene(m_scene);

    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setDragMode(QGraphicsView::NoDrag);
    setBackgroundBrush(QColor(30, 30, 35));
    setFrameShape(QFrame::NoFrame);
    setMouseTracking(true);

    // Sync document changes to scene
    connect(&m_doc, &Document::entityAdded,   this, &ViewportWidget::onEntityAdded);
    connect(&m_doc, &Document::entityRemoved, this, &ViewportWidget::onEntityRemoved);
    connect(&m_doc, &Document::documentCleared, this, &ViewportWidget::onDocumentCleared);

    // Show (0,0) at center initially
    centerOn(0.0, 0.0);
}

void ViewportWidget::setActiveTool(Tool* tool) {
    if (m_activeTool)
        m_activeTool->deactivate();

    // Wire SelectTool's delete signal
    if (auto* sel = qobject_cast<SelectTool*>(m_activeTool))
        disconnect(sel, &SelectTool::deleteRequested, nullptr, nullptr);

    m_activeTool = tool;

    if (m_activeTool) {
        m_activeTool->activate();
        connect(m_activeTool, &Tool::requestUpdate, this,
            [this]() { viewport()->update(); });

        if (auto* sel = qobject_cast<SelectTool*>(tool)) {
            connect(sel, &SelectTool::deleteRequested, this,
                [this](Entity::Id id) {
                    m_undoMgr.execute(
                        std::make_unique<DeleteEntityCommand>(m_doc, id));
                });
        }
    }

    if (tool)
        setCursor(tool->cursor());
    else
        setCursor(Qt::ArrowCursor);
}

// ---- Zoom helpers -------------------------------------------------------

double ViewportWidget::pixelsPerUnit() const {
    return transform().m11(); // horizontal scale factor
}

void ViewportWidget::zoomToFit() {
    if (m_doc.entities().empty()) return;
    QRectF bounds;
    for (const auto& e : m_doc.entities())
        bounds = bounds.isNull() ? e->boundingRect() : bounds.united(e->boundingRect());
    bounds.adjust(-bounds.width() * 0.1, -bounds.height() * 0.1,
                   bounds.width() * 0.1,  bounds.height() * 0.1);
    fitInView(bounds, Qt::KeepAspectRatio);
}

void ViewportWidget::zoomIn() {
    if (pixelsPerUnit() < kMaxZoom)
        scale(kZoomStep, kZoomStep);
}

void ViewportWidget::zoomOut() {
    if (pixelsPerUnit() > kMinZoom)
        scale(1.0 / kZoomStep, 1.0 / kZoomStep);
}

// ---- Grid rendering -----------------------------------------------------

void ViewportWidget::drawGrid(QPainter* painter, const QRectF& rect) {
    const double zoom     = pixelsPerUnit();
    double       gridStep = m_snapEngine.settings().gridSize;

    // Adaptive grid: switch to coarser spacing when zoomed out
    while (gridStep * zoom < 8.0)  gridStep *= 10.0;
    while (gridStep * zoom > 100.0) gridStep *= 0.1;

    const double majorStep = gridStep * 10.0;

    const double left  = std::floor(rect.left()  / gridStep) * gridStep;
    const double top   = std::floor(rect.top()   / gridStep) * gridStep;
    const double right = rect.right();
    const double bot   = rect.bottom();

    // Minor grid dots
    painter->setPen(QPen(QColor(60, 62, 68), 0.5));
    for (double x = left; x <= right; x += gridStep)
        for (double y = top; y <= bot; y += gridStep)
            painter->drawPoint(QPointF(x, y));

    // Major grid lines
    painter->setPen(QPen(QColor(55, 58, 65), 0));
    for (double x = std::floor(rect.left() / majorStep) * majorStep; x <= right; x += majorStep)
        painter->drawLine(QPointF(x, top), QPointF(x, bot));
    for (double y = std::floor(rect.top() / majorStep) * majorStep; y <= bot; y += majorStep)
        painter->drawLine(QPointF(left, y), QPointF(right, y));

    // Axes
    painter->setPen(QPen(QColor(80, 85, 95), 0));
    painter->drawLine(QPointF(rect.left(), 0), QPointF(rect.right(), 0));
    painter->drawLine(QPointF(0, rect.top()), QPointF(0, rect.bottom()));
}

void ViewportWidget::drawBackground(QPainter* painter, const QRectF& rect) {
    painter->fillRect(rect, QColor(30, 30, 35));
    drawGrid(painter, rect);
}

// ---- Snap indicator and tool preview ------------------------------------

void ViewportWidget::drawSnapIndicator(QPainter* painter) {
    if (!m_currentSnap) return;

    const QPointF& pt = m_currentSnap->point;
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);

    QColor color;
    QString label;
    switch (m_currentSnap->type) {
    case SnapType::Grid:      color = QColor(120, 120, 140); label = QStringLiteral("GRD"); break;
    case SnapType::Endpoint:  color = QColor(255, 80,  80);  label = QStringLiteral("END"); break;
    case SnapType::Midpoint:  color = QColor(80,  200, 80);  label = QStringLiteral("MID"); break;
    case SnapType::Center:    color = QColor(80,  160, 255); label = QStringLiteral("CEN"); break;
    }

    const double sz = 6.0 / pixelsPerUnit();
    painter->setPen(QPen(color, 1.5 / pixelsPerUnit()));
    painter->setBrush(Qt::NoBrush);

    if (m_currentSnap->type == SnapType::Grid) {
        painter->drawRect(QRectF(pt.x() - sz, pt.y() - sz, sz * 2, sz * 2));
    } else {
        painter->drawEllipse(pt, sz, sz);
        painter->drawLine(QPointF(pt.x() - sz * 1.6, pt.y()),
                          QPointF(pt.x() + sz * 1.6, pt.y()));
        painter->drawLine(QPointF(pt.x(), pt.y() - sz * 1.6),
                          QPointF(pt.x(), pt.y() + sz * 1.6));
    }
    painter->restore();
}

void ViewportWidget::drawForeground(QPainter* painter, const QRectF& rect) {
    Q_UNUSED(rect)
    drawSnapIndicator(painter);
    if (m_activeTool)
        m_activeTool->drawPreview(painter);
}

// ---- Input handling -----------------------------------------------------

QPointF ViewportWidget::mapToWorld(QPoint screenPos) const {
    return mapToScene(screenPos);
}

void ViewportWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::MiddleButton) {
        m_panning  = true;
        m_panStart = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    if (m_activeTool) {
        const QPointF world = m_currentSnap ? m_currentSnap->point
                                             : mapToWorld(event->pos());
        m_activeTool->onPress(world, event->button());
    } else {
        QGraphicsView::mousePressEvent(event);
    }
}

void ViewportWidget::mouseMoveEvent(QMouseEvent* event) {
    if (m_panning) {
        const QPointF delta = mapToScene(event->pos()) - mapToScene(m_panStart);
        m_panStart = event->pos();
        translate(delta.x(), delta.y());
        viewport()->update();
        return;
    }

    m_cursorWorld  = mapToWorld(event->pos());
    m_currentSnap  = m_snapEngine.snap(m_cursorWorld, pixelsPerUnit());
    const QPointF snapped = m_currentSnap ? m_currentSnap->point : m_cursorWorld;

    emit cursorWorldPos(snapped);

    if (m_currentSnap) {
        switch (m_currentSnap->type) {
        case SnapType::Grid:     emit snapInfo(QStringLiteral("Grid"));     break;
        case SnapType::Endpoint: emit snapInfo(QStringLiteral("Endpoint")); break;
        case SnapType::Midpoint: emit snapInfo(QStringLiteral("Midpoint")); break;
        case SnapType::Center:   emit snapInfo(QStringLiteral("Center"));   break;
        }
    } else {
        emit snapInfo({});
    }

    if (m_activeTool)
        m_activeTool->onMove(snapped);
    else
        QGraphicsView::mouseMoveEvent(event);
}

void ViewportWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::MiddleButton && m_panning) {
        m_panning = false;
        setCursor(m_activeTool ? m_activeTool->cursor() : QCursor(Qt::ArrowCursor));
        event->accept();
        return;
    }

    if (m_activeTool) {
        const QPointF world = m_currentSnap ? m_currentSnap->point
                                             : mapToWorld(event->pos());
        m_activeTool->onRelease(world, event->button());
    } else {
        QGraphicsView::mouseReleaseEvent(event);
    }
}

void ViewportWidget::wheelEvent(QWheelEvent* event) {
    const double factor = event->angleDelta().y() > 0 ? kZoomStep : 1.0 / kZoomStep;
    const double newZoom = pixelsPerUnit() * factor;
    if (newZoom < kMinZoom || newZoom > kMaxZoom) return;

    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    scale(factor, factor);
}

void ViewportWidget::keyPressEvent(QKeyEvent* event) {
    if (m_activeTool) {
        m_activeTool->onKey(event->key());
        if (event->isAccepted()) return;
    }
    QGraphicsView::keyPressEvent(event);
}

// ---- Document → Scene sync ----------------------------------------------

void ViewportWidget::onEntityAdded(std::shared_ptr<Entity> entity) {
    EntityItem* item = nullptr;

    switch (entity->type()) {
    case EntityType::Line: {
        auto line = std::static_pointer_cast<LineEntity>(entity);
        item = new LineItem(std::move(line));
        break;
    }
    case EntityType::Circle: {
        auto circle = std::static_pointer_cast<CircleEntity>(entity);
        item = new CircleItem(std::move(circle));
        break;
    }
    case EntityType::Arc: {
        auto arc = std::static_pointer_cast<ArcEntity>(entity);
        item = new ArcItem(std::move(arc));
        break;
    }
    }

    if (item) {
        m_scene->addItem(item);
        m_itemMap[entity->id()] = item;
    }
}

void ViewportWidget::onEntityRemoved(Entity::Id id) {
    auto it = m_itemMap.find(id);
    if (it != m_itemMap.end()) {
        m_scene->removeItem(it->second);
        delete it->second;
        m_itemMap.erase(it);
    }
}

void ViewportWidget::onDocumentCleared() {
    m_scene->clear();
    m_itemMap.clear();
}

} // namespace cad
