#pragma once
#include "domain/Document.h"
#include "commands/UndoRedoManager.h"
#include <QMainWindow>
#include <memory>

namespace cad {

class ViewportWidget;
class LayerPanel;
class Tool;
class LineTool;
class CircleTool;
class ArcTool;
class SelectTool;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onNew();
    void onExportDxf();
    void onUndo();
    void onRedo();
    void onDeleteSelected();
    void onZoomToFit();
    void onUndoStackChanged();
    void onCursorPos(QPointF pos);
    void onSnapInfo(QString info);

    void setToolSelect();
    void setToolLine();
    void setToolCircle();
    void setToolArc();

private:
    void buildMenuBar();
    void buildToolBar();
    void buildStatusBar();
    void buildDocks();

    Document         m_doc;
    UndoRedoManager  m_undoMgr;

    ViewportWidget*  m_viewport{nullptr};
    LayerPanel*      m_layerPanel{nullptr};

    std::unique_ptr<SelectTool> m_selectTool;
    std::unique_ptr<LineTool>   m_lineTool;
    std::unique_ptr<CircleTool> m_circleTool;
    std::unique_ptr<ArcTool>    m_arcTool;

    // Status bar labels
    QWidget* m_coordLabel{nullptr};
    QWidget* m_snapLabel{nullptr};
    QWidget* m_hintLabel{nullptr};

    QAction* m_undoAction{nullptr};
    QAction* m_redoAction{nullptr};
    QAction* m_deleteAction{nullptr};

    void updateStatusHint(const QString& hint);
};

} // namespace cad
