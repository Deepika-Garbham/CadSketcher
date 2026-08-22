#include <QTest>
#include "snap/SnapEngine.h"
#include "domain/Document.h"
#include "domain/LineEntity.h"
#include "domain/CircleEntity.h"

class TestSnap : public QObject {
    Q_OBJECT
private slots:
    void snapToGrid();
    void snapToEndpoint();
    void snapToMidpoint();
    void snapToCenter();
    void entitySnapTakesPriority();
};

void TestSnap::snapToGrid() {
    cad::Document doc;
    cad::SnapEngine engine(doc);
    engine.settings().gridSize         = 10.0;
    engine.settings().endpointEnabled  = false;
    engine.settings().midpointEnabled  = false;
    engine.settings().centerEnabled    = false;

    auto result = engine.snap({13.0, 27.0}, 1.0);
    QVERIFY(result.has_value());
    QCOMPARE(result->type, cad::SnapType::Grid);
    QCOMPARE(result->point, QPointF(10.0, 30.0));
}

void TestSnap::snapToEndpoint() {
    cad::Document doc;
    doc.addEntity(std::make_shared<cad::LineEntity>(QPointF{50, 50}, QPointF{100, 100}));

    cad::SnapEngine engine(doc);
    engine.settings().gridEnabled = false;

    const double zoom = 2.0; // 2 pixels per unit
    auto result = engine.snap({51.0, 51.0}, zoom); // 2 units away = 4 pixels < threshold
    QVERIFY(result.has_value());
    QCOMPARE(result->type, cad::SnapType::Endpoint);
    QCOMPARE(result->point, QPointF(50.0, 50.0));
}

void TestSnap::snapToMidpoint() {
    cad::Document doc;
    doc.addEntity(std::make_shared<cad::LineEntity>(QPointF{0, 0}, QPointF{100, 0}));

    cad::SnapEngine engine(doc);
    engine.settings().gridEnabled    = false;
    engine.settings().endpointEnabled = false;

    auto result = engine.snap({51.0, 0.0}, 2.0);
    QVERIFY(result.has_value());
    QCOMPARE(result->type, cad::SnapType::Midpoint);
    QCOMPARE(result->point, QPointF(50.0, 0.0));
}

void TestSnap::snapToCenter() {
    cad::Document doc;
    doc.addEntity(std::make_shared<cad::CircleEntity>(QPointF{200, 200}, 40.0));

    cad::SnapEngine engine(doc);
    engine.settings().gridEnabled    = false;
    engine.settings().endpointEnabled = false;
    engine.settings().midpointEnabled = false;

    auto result = engine.snap({202.0, 199.0}, 2.0);
    QVERIFY(result.has_value());
    QCOMPARE(result->type, cad::SnapType::Center);
    QCOMPARE(result->point, QPointF(200.0, 200.0));
}

void TestSnap::entitySnapTakesPriority() {
    cad::Document doc;
    doc.addEntity(std::make_shared<cad::LineEntity>(QPointF{10, 10}, QPointF{20, 20}));

    cad::SnapEngine engine(doc);
    engine.settings().gridSize = 10.0; // grid would snap to (10,10) too

    // Point exactly at endpoint — entity snap must win over grid
    auto result = engine.snap({10.1, 10.1}, 10.0);
    QVERIFY(result.has_value());
    QCOMPARE(result->type, cad::SnapType::Endpoint);
}

QTEST_MAIN(TestSnap)
#include "test_snap.moc"
