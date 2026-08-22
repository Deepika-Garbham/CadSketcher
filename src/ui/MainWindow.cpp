#include "MainWindow.h"
#include "ViewportWidget.h"
#include "LayerPanel.h"
#include "tools/SelectTool.h"
#include "tools/LineTool.h"
#include "tools/CircleTool.h"
#include "tools/ArcTool.h"
#include "io/DxfExporter.h"
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QDockWidget>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QCloseEvent>
#include <QActionGroup>
#include <QApplication>

namespace cad {

// -------------------------------------------------------------------------
// Dark application palette applied once at startup via main.cpp.
// -------------------------------------------------------------------------

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("CAD Sketcher"));
    resize(1280, 800);

    // Instantiate tools (they outlive the viewport)
    m_selectTool = std::make_unique<SelectTool>(m_doc, m_undoMgr);
    m_lineTool   = std::make_unique<LineTool>(m_doc, m_undoMgr);
    m_circleTool = std::make_unique<CircleTool>(m_doc, m_undoMgr);
    m_arcTool    = std::make_unique<ArcTool>(m_doc, m_undoMgr);

    // Central viewport
    m_viewport = new ViewportWidget(m_doc, m_undoMgr, this);
    setCentralWidget(m_viewport);

    buildMenuBar();
    buildToolBar();
    buildStatusBar();
    buildDocks();

    // Wire undo stack changes to menu enable state
    connect(&m_undoMgr, &UndoRedoManager::stackChanged,
            this, &MainWindow::onUndoStackChanged);
    connect(m_viewport, &ViewportWidget::cursorWorldPos,
            this, &MainWindow::onCursorPos);
    connect(m_viewport, &ViewportWidget::snapInfo,
            this, &MainWindow::onSnapInfo);

    // Start with select tool
    setToolSelect();
    onUndoStackChanged();
}

MainWindow::~MainWindow() = default;

void MainWindow::buildMenuBar() {
    auto* fileMenu = menuBar()->addMenu(QStringLiteral("&File"));
    fileMenu->addAction(QStringLiteral("&New"),     this, &MainWindow::onNew,      QKeySequence::New);
    fileMenu->addSeparator();
    fileMenu->addAction(QStringLiteral("Export &DXF…"), this, &MainWindow::onExportDxf);
    fileMenu->addSeparator();
    fileMenu->addAction(QStringLiteral("&Quit"),    qApp, &QApplication::quit,     QKeySequence::Quit);

    auto* editMenu = menuBar()->addMenu(QStringLiteral("&Edit"));
    m_undoAction = editMenu->addAction(QStringLiteral("&Undo"), this, &MainWindow::onUndo,
                                        QKeySequence::Undo);
    m_redoAction = editMenu->addAction(QStringLiteral("&Redo"), this, &MainWindow::onRedo,
                                        QKeySequence::Redo);
    editMenu->addSeparator();
    m_deleteAction = editMenu->addAction(QStringLiteral("&Delete"),
                                          this, &MainWindow::onDeleteSelected,
                                          QKeySequence::Delete);

    auto* drawMenu  = menuBar()->addMenu(QStringLiteral("&Draw"));
    drawMenu->addAction(QStringLiteral("&Select (S)"),  this, &MainWindow::setToolSelect);
    drawMenu->addAction(QStringLiteral("&Line   (L)"),  this, &MainWindow::setToolLine);
    drawMenu->addAction(QStringLiteral("&Circle (C)"),  this, &MainWindow::setToolCircle);
    drawMenu->addAction(QStringLiteral("&Arc    (A)"),  this, &MainWindow::setToolArc);

    auto* viewMenu  = menuBar()->addMenu(QStringLiteral("&View"));
    viewMenu->addAction(QStringLiteral("Zoom to &Fit (F)"), this, &MainWindow::onZoomToFit);
    viewMenu->addAction(QStringLiteral("Zoom &In"),   m_viewport, &ViewportWidget::zoomIn,  QKeySequence::ZoomIn);
    viewMenu->addAction(QStringLiteral("Zoom &Out"),  m_viewport, &ViewportWidget::zoomOut, QKeySequence::ZoomOut);
}

void MainWindow::buildToolBar() {
    auto* tb = addToolBar(QStringLiteral("Tools"));
    tb->setMovable(false);
    tb->setIconSize(QSize(20, 20));

    auto* grp = new QActionGroup(this);
    grp->setExclusive(true);

    auto makeToolAction = [&](const QString& text, const QString& shortcut,
                               auto slot, const QColor& color) {
        auto* act = tb->addAction(text);
        act->setShortcut(QKeySequence(shortcut));
        act->setCheckable(true);
        act->setToolTip(text + QStringLiteral(" (") + shortcut + QStringLiteral(")"));
        QPixmap px(20, 20);
        px.fill(color);
        act->setIcon(QIcon(px));
        grp->addAction(act);
        connect(act, &QAction::triggered, this, slot);
        return act;
    };

    auto* selAct    = makeToolAction(QStringLiteral("Select"),  QStringLiteral("S"),
                                     &MainWindow::setToolSelect, QColor(100, 140, 200));
    auto* lineAct   = makeToolAction(QStringLiteral("Line"),    QStringLiteral("L"),
                                     &MainWindow::setToolLine,   QColor(220, 180, 60));
    auto* circleAct = makeToolAction(QStringLiteral("Circle"),  QStringLiteral("C"),
                                     &MainWindow::setToolCircle, QColor(80,  200, 120));
    auto* arcAct    = makeToolAction(QStringLiteral("Arc"),     QStringLiteral("A"),
                                     &MainWindow::setToolArc,    QColor(200, 100, 160));

    Q_UNUSED(selAct) Q_UNUSED(lineAct) Q_UNUSED(circleAct) Q_UNUSED(arcAct)

    tb->addSeparator();
    tb->addAction(QStringLiteral("Zoom Fit"), this, &MainWindow::onZoomToFit)
       ->setShortcut(QKeySequence(QStringLiteral("F")));
    tb->addAction(QStringLiteral("Undo"), this, &MainWindow::onUndo)
       ->setShortcut(QKeySequence::Undo);
    tb->addAction(QStringLiteral("Redo"), this, &MainWindow::onRedo)
       ->setShortcut(QKeySequence::Redo);
}

void MainWindow::buildStatusBar() {
    auto makeLabel = [&](int minWidth) {
        auto* lbl = new QLabel(this);
        lbl->setMinimumWidth(minWidth);
        lbl->setStyleSheet(QStringLiteral("color: #aaa; padding: 0 6px;"));
        statusBar()->addWidget(lbl);
        return lbl;
    };

    m_coordLabel = makeLabel(220);
    m_snapLabel  = makeLabel(100);
    m_hintLabel  = makeLabel(300);
}

void MainWindow::buildDocks() {
    m_layerPanel = new LayerPanel(m_doc, this);
    auto* dock = new QDockWidget(QStringLiteral("Layers"), this);
    dock->setWidget(m_layerPanel);
    dock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::RightDockWidgetArea, dock);
}

// ---- Tool switching ------------------------------------------------------

void MainWindow::setToolSelect()  {
    m_viewport->setActiveTool(m_selectTool.get());
    updateStatusHint(m_selectTool->statusHint());
}
void MainWindow::setToolLine()    {
    m_viewport->setActiveTool(m_lineTool.get());
    updateStatusHint(m_lineTool->statusHint());
}
void MainWindow::setToolCircle()  {
    m_viewport->setActiveTool(m_circleTool.get());
    updateStatusHint(m_circleTool->statusHint());
}
void MainWindow::setToolArc()     {
    m_viewport->setActiveTool(m_arcTool.get());
    updateStatusHint(m_arcTool->statusHint());
}

// ---- Actions -------------------------------------------------------------

void MainWindow::onNew() {
    if (m_doc.isModified()) {
        const auto reply = QMessageBox::question(this,
            QStringLiteral("New Document"),
            QStringLiteral("Discard unsaved changes?"),
            QMessageBox::Yes | QMessageBox::No);
        if (reply != QMessageBox::Yes) return;
    }
    m_doc.clear();
    m_undoMgr.clear();
}

void MainWindow::onExportDxf() {
    const QString path = QFileDialog::getSaveFileName(this,
        QStringLiteral("Export DXF"), {},
        QStringLiteral("DXF Files (*.dxf)"));
    if (path.isEmpty()) return;

    DxfExporter exp;
    QString error;
    if (!exp.exportDocument(m_doc, path, error))
        QMessageBox::critical(this, QStringLiteral("Export Failed"), error);
    else
        statusBar()->showMessage(
            QStringLiteral("Exported: ") + path, 4000);
}

void MainWindow::onUndo()    { m_undoMgr.undo(); }
void MainWindow::onRedo()    { m_undoMgr.redo(); }

void MainWindow::onDeleteSelected() {
    if (m_viewport->activeTool())
        m_viewport->activeTool()->onKey(Qt::Key_Delete);
}

void MainWindow::onZoomToFit() { m_viewport->zoomToFit(); }

void MainWindow::onUndoStackChanged() {
    m_undoAction->setEnabled(m_undoMgr.canUndo());
    m_redoAction->setEnabled(m_undoMgr.canRedo());
    if (m_undoMgr.canUndo())
        m_undoAction->setText(QStringLiteral("&Undo ") + m_undoMgr.undoDescription());
    else
        m_undoAction->setText(QStringLiteral("&Undo"));
    if (m_undoMgr.canRedo())
        m_redoAction->setText(QStringLiteral("&Redo ") + m_undoMgr.redoDescription());
    else
        m_redoAction->setText(QStringLiteral("&Redo"));
}

void MainWindow::onCursorPos(QPointF pos) {
    static_cast<QLabel*>(m_coordLabel)->setText(
        QStringLiteral("  X: %1   Y: %2")
            .arg(pos.x(), 8, 'f', 3)
            .arg(-pos.y(), 8, 'f', 3)); // negate Y for display (Y-up convention)
}

void MainWindow::onSnapInfo(QString info) {
    static_cast<QLabel*>(m_snapLabel)->setText(
        info.isEmpty() ? QString{} : QStringLiteral("Snap: ") + info);
}

void MainWindow::updateStatusHint(const QString& hint) {
    static_cast<QLabel*>(m_hintLabel)->setText(hint);
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (m_doc.isModified()) {
        const auto reply = QMessageBox::question(this,
            QStringLiteral("Quit"),
            QStringLiteral("Discard unsaved changes and quit?"),
            QMessageBox::Yes | QMessageBox::No);
        if (reply != QMessageBox::Yes) { event->ignore(); return; }
    }
    event->accept();
}

} // namespace cad
