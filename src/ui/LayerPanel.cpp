#include "LayerPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QColorDialog>
#include <QHeaderView>
#include <QLabel>

namespace cad {

static constexpr int kColVisible = 0;
static constexpr int kColName    = 1;
static constexpr int kColColor   = 2;
static constexpr int kColLocked  = 3;

LayerPanel::LayerPanel(Document& doc, QWidget* parent)
    : QWidget(parent), m_doc(doc)
{
    setMinimumWidth(180);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);

    auto* title = new QLabel(QStringLiteral("Layers"), this);
    title->setStyleSheet(QStringLiteral(
        "font-weight: bold; color: #aaa; padding: 2px;"));
    layout->addWidget(title);

    m_tree = new QTreeWidget(this);
    m_tree->setColumnCount(4);
    m_tree->setHeaderLabels({QStringLiteral("V"), QStringLiteral("Name"),
                              QStringLiteral("Color"), QStringLiteral("L")});
    m_tree->header()->setSectionResizeMode(kColName, QHeaderView::Stretch);
    m_tree->header()->resizeSection(kColVisible, 22);
    m_tree->header()->resizeSection(kColColor,   24);
    m_tree->header()->resizeSection(kColLocked,  22);
    m_tree->setRootIsDecorated(false);
    m_tree->setStyleSheet(QStringLiteral(
        "QTreeWidget { background: #222; color: #ddd; border: none; }"
        "QTreeWidget::item:selected { background: #2a6090; }"
        "QHeaderView::section { background: #2a2a2a; color: #aaa; border: none; }"));
    layout->addWidget(m_tree);

    auto* btnRow = new QHBoxLayout;
    m_addBtn = new QPushButton(QStringLiteral("+"), this);
    m_addBtn->setFixedWidth(28);
    m_addBtn->setToolTip(QStringLiteral("Add layer"));
    m_removeBtn = new QPushButton(QStringLiteral("−"), this);
    m_removeBtn->setFixedWidth(28);
    m_removeBtn->setToolTip(QStringLiteral("Remove selected layer"));
    btnRow->addWidget(m_addBtn);
    btnRow->addWidget(m_removeBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    connect(m_addBtn,    &QPushButton::clicked, this, &LayerPanel::onAddLayer);
    connect(m_removeBtn, &QPushButton::clicked, this, &LayerPanel::onRemoveLayer);
    connect(m_tree, &QTreeWidget::itemDoubleClicked,
            this,   &LayerPanel::onItemDoubleClicked);
    connect(m_tree, &QTreeWidget::itemChanged,
            this,   &LayerPanel::onItemChanged);
    connect(&m_doc, &Document::layerChanged, this, &LayerPanel::refresh);

    refresh();
}

void LayerPanel::refresh() {
    m_ignoreSignals = true;
    m_tree->clear();

    for (const auto& layer : m_doc.layers()) {
        auto* item = new QTreeWidgetItem(m_tree);
        buildRow(item, layer);
        if (layer.name() == m_doc.activeLayer())
            m_tree->setCurrentItem(item);
    }
    m_ignoreSignals = false;
}

void LayerPanel::buildRow(QTreeWidgetItem* item, const Layer& layer) {
    // Visibility checkbox
    item->setCheckState(kColVisible,
        layer.isVisible() ? Qt::Checked : Qt::Unchecked);

    // Name
    item->setText(kColName, layer.name());
    item->setFlags(item->flags() | Qt::ItemIsEditable);

    // Color swatch
    QPixmap px(16, 16);
    px.fill(layer.color());
    item->setIcon(kColColor, QIcon(px));

    // Lock
    item->setCheckState(kColLocked,
        layer.isLocked() ? Qt::Checked : Qt::Unchecked);
}

void LayerPanel::onAddLayer() {
    bool ok = false;
    const QString name = QInputDialog::getText(this,
        QStringLiteral("New Layer"),
        QStringLiteral("Layer name:"),
        QLineEdit::Normal,
        QStringLiteral("Layer") + QString::number(m_doc.layers().size()),
        &ok);
    if (ok && !name.isEmpty())
        m_doc.addLayer(Layer{name});
}

void LayerPanel::onRemoveLayer() {
    if (auto* item = m_tree->currentItem())
        m_doc.removeLayer(item->text(kColName));
}

void LayerPanel::onItemDoubleClicked(QTreeWidgetItem* item, int column) {
    if (column != kColColor) {
        // Set as active layer on name double-click
        m_doc.setActiveLayer(item->text(kColName));
        return;
    }

    // Pick color
    const QString layerName = item->text(kColName);
    Layer* layer = m_doc.findLayer(layerName);
    if (!layer) return;

    const QColor chosen = QColorDialog::getColor(layer->color(), this,
        QStringLiteral("Layer Color"));
    if (chosen.isValid()) {
        layer->setColor(chosen);
        QPixmap px(16, 16);
        px.fill(chosen);
        item->setIcon(kColColor, QIcon(px));
    }
}

void LayerPanel::onItemChanged(QTreeWidgetItem* item, int column) {
    if (m_ignoreSignals) return;
    const QString layerName = item->text(kColName);
    Layer* layer = m_doc.findLayer(layerName);
    if (!layer) return;

    if (column == kColVisible)
        layer->setVisible(item->checkState(kColVisible) == Qt::Checked);
    else if (column == kColLocked)
        layer->setLocked(item->checkState(kColLocked) == Qt::Checked);
}

} // namespace cad
