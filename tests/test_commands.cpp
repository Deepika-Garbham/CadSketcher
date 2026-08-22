#include <QTest>
#include "domain/Document.h"
#include "domain/LineEntity.h"
#include "commands/UndoRedoManager.h"
#include "commands/AddEntityCommand.h"
#include "commands/DeleteEntityCommand.h"

class TestCommands : public QObject {
    Q_OBJECT
private slots:
    void addEntityCommand();
    void undoAddEntity();
    void deleteEntityCommand();
    void undoDeleteEntity();
    void redoAfterUndo();
    void undoStackLimit();
};

void TestCommands::addEntityCommand() {
    cad::Document doc;
    cad::UndoRedoManager mgr;
    QCOMPARE(doc.entities().size(), std::size_t(0));

    auto line = std::make_shared<cad::LineEntity>(QPointF{0,0}, QPointF{1,1});
    mgr.execute(std::make_unique<cad::AddEntityCommand>(doc, line));

    QCOMPARE(doc.entities().size(), std::size_t(1));
    QVERIFY(mgr.canUndo());
    QVERIFY(!mgr.canRedo());
}

void TestCommands::undoAddEntity() {
    cad::Document doc;
    cad::UndoRedoManager mgr;

    auto line = std::make_shared<cad::LineEntity>(QPointF{0,0}, QPointF{1,1});
    mgr.execute(std::make_unique<cad::AddEntityCommand>(doc, line));
    QCOMPARE(doc.entities().size(), std::size_t(1));

    mgr.undo();
    QCOMPARE(doc.entities().size(), std::size_t(0));
    QVERIFY(!mgr.canUndo());
    QVERIFY(mgr.canRedo());
}

void TestCommands::deleteEntityCommand() {
    cad::Document doc;
    cad::UndoRedoManager mgr;

    auto line = std::make_shared<cad::LineEntity>(QPointF{5,5}, QPointF{10,10});
    doc.addEntity(line);
    const auto id = line->id();

    mgr.execute(std::make_unique<cad::DeleteEntityCommand>(doc, id));
    QCOMPARE(doc.entities().size(), std::size_t(0));
}

void TestCommands::undoDeleteEntity() {
    cad::Document doc;
    cad::UndoRedoManager mgr;

    auto line = std::make_shared<cad::LineEntity>(QPointF{5,5}, QPointF{10,10});
    doc.addEntity(line);
    const auto id = line->id();

    mgr.execute(std::make_unique<cad::DeleteEntityCommand>(doc, id));
    QCOMPARE(doc.entities().size(), std::size_t(0));

    mgr.undo();
    QCOMPARE(doc.entities().size(), std::size_t(1));
}

void TestCommands::redoAfterUndo() {
    cad::Document doc;
    cad::UndoRedoManager mgr;

    auto line = std::make_shared<cad::LineEntity>(QPointF{0,0}, QPointF{1,1});
    mgr.execute(std::make_unique<cad::AddEntityCommand>(doc, line));
    mgr.undo();
    QCOMPARE(doc.entities().size(), std::size_t(0));

    mgr.redo();
    QCOMPARE(doc.entities().size(), std::size_t(1));
}

void TestCommands::undoStackLimit() {
    cad::Document doc;
    cad::UndoRedoManager mgr;

    // Execute 105 commands — only 100 should remain in undo stack
    for (int i = 0; i < 105; ++i) {
        auto line = std::make_shared<cad::LineEntity>(QPointF{0,0}, QPointF{1,1});
        mgr.execute(std::make_unique<cad::AddEntityCommand>(doc, line));
    }

    // Undo all 100 that are retained
    int undoCount = 0;
    while (mgr.canUndo()) { mgr.undo(); ++undoCount; }
    QCOMPARE(undoCount, 100);
}

QTEST_MAIN(TestCommands)
#include "test_commands.moc"
