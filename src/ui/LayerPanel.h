#pragma once
#include "domain/Document.h"
#include <QWidget>
#include <QTreeWidget>
#include <QPushButton>

namespace cad {

class LayerPanel : public QWidget {
    Q_OBJECT
public:
    explicit LayerPanel(Document& doc, QWidget* parent = nullptr);

    void refresh();

private slots:
    void onAddLayer();
    void onRemoveLayer();
    void onItemDoubleClicked(QTreeWidgetItem* item, int column);
    void onItemChanged(QTreeWidgetItem* item, int column);

private:
    void buildRow(QTreeWidgetItem* item, const Layer& layer);

    Document&     m_doc;
    QTreeWidget*  m_tree{nullptr};
    QPushButton*  m_addBtn{nullptr};
    QPushButton*  m_removeBtn{nullptr};

    bool m_ignoreSignals{false};
};

} // namespace cad
