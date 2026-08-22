#include <QTest>
#include "domain/LineEntity.h"
#include "domain/CircleEntity.h"
#include "domain/ArcEntity.h"

class TestGeometry : public QObject {
    Q_OBJECT
private slots:
    void lineLength();
    void lineMidpoint();
    void lineBoundingRect();
    void circleArea();
    void arcSpan();
    void arcSpanWraparound();
    void arcEndpoints();
    void entityClone();
};

void TestGeometry::lineLength() {
    cad::LineEntity line({0, 0}, {3, 4});
    QCOMPARE(line.length(), 5.0);
}

void TestGeometry::lineMidpoint() {
    cad::LineEntity line({0, 0}, {10, 20});
    const QPointF mid = line.midpoint();
    QCOMPARE(mid.x(), 5.0);
    QCOMPARE(mid.y(), 10.0);
}

void TestGeometry::lineBoundingRect() {
    cad::LineEntity line({-5, -3}, {7, 8});
    const QRectF bb = line.boundingRect();
    QVERIFY(bb.contains(-5, -3));
    QVERIFY(bb.contains(7, 8));
}

void TestGeometry::circleArea() {
    cad::CircleEntity circle({0, 0}, 5.0);
    QCOMPARE(circle.radius(), 5.0);
    const QRectF bb = circle.boundingRect();
    QVERIFY(bb.width() >= 10.0);
    QVERIFY(bb.height() >= 10.0);
}

void TestGeometry::arcSpan() {
    cad::ArcEntity arc({0, 0}, 10.0, 0.0, 90.0);
    QCOMPARE(arc.spanAngle(), 90.0);
}

void TestGeometry::arcSpanWraparound() {
    // Wrap-around arc: start=300, end=60 → span=120
    cad::ArcEntity arc({0, 0}, 10.0, 300.0, 60.0);
    QCOMPARE(arc.spanAngle(), 120.0);
}

void TestGeometry::arcEndpoints() {
    cad::ArcEntity arc({0, 0}, 10.0, 0.0, 90.0);
    const QPointF sp = arc.startPoint();
    // At 0° in screen coords: x = 10, y = 0
    QVERIFY(qFuzzyCompare(sp.x(), 10.0));
    QVERIFY(qAbs(sp.y()) < 1e-9);
}

void TestGeometry::entityClone() {
    cad::LineEntity orig({1, 2}, {3, 4});
    auto clone = orig.clone();
    QVERIFY(clone->id() != orig.id());     // new ID assigned
    QCOMPARE(clone->type(), orig.type());
    const auto& clonedLine = static_cast<const cad::LineEntity&>(*clone);
    QCOMPARE(clonedLine.start(), orig.start());
    QCOMPARE(clonedLine.end(),   orig.end());
}

QTEST_MAIN(TestGeometry)
#include "test_geometry.moc"
