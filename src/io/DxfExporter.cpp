#include "DxfExporter.h"
#include "domain/Document.h"
#include "domain/LineEntity.h"
#include "domain/CircleEntity.h"
#include "domain/ArcEntity.h"
#include <QFile>
#include <QTextStream>

namespace cad {

// DXF coordinate helper: flip Y axis (screen Y-down → DXF Y-up).
static double dxfY(double screenY) { return -screenY; }

bool DxfExporter::exportDocument(const Document& doc,
                                  const QString& filePath,
                                  QString& outError) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        outError = QStringLiteral("Cannot open file: ") + file.errorString();
        return false;
    }

    QTextStream s(&file);
    s.setRealNumberPrecision(6);
    s.setRealNumberNotation(QTextStream::FixedNotation);

    // --- HEADER ---
    s << "  0\nSECTION\n  2\nHEADER\n"
      << "  9\n$ACADVER\n  1\nAC1009\n"
      << "  0\nENDSEC\n";

    // --- TABLES (layers) ---
    s << "  0\nSECTION\n  2\nTABLES\n"
      << "  0\nTABLE\n  2\nLAYER\n";

    for (const auto& layer : doc.layers()) {
        s << "  0\nLAYER\n"
          << "  2\n" << layer.name() << "\n"
          << " 70\n0\n";       // flags: 0 = on/unlocked
        // Convert QColor to AutoCAD color index (approximate)
        const QColor c = layer.color();
        int acad = 7; // white by default
        if (c == QColor(Qt::red))    acad = 1;
        if (c == QColor(Qt::yellow)) acad = 2;
        if (c == QColor(Qt::green))  acad = 3;
        if (c == QColor(Qt::cyan))   acad = 4;
        if (c == QColor(Qt::blue))   acad = 5;
        if (c == QColor(Qt::magenta))acad = 6;
        s << " 62\n" << acad << "\n";
        s << "  6\nCONTINUOUS\n";
    }

    s << "  0\nENDTAB\n  0\nENDSEC\n";

    // --- ENTITIES ---
    s << "  0\nSECTION\n  2\nENTITIES\n";

    for (const auto& entity : doc.entities()) {
        switch (entity->type()) {

        case EntityType::Line: {
            const auto& line = static_cast<const LineEntity&>(*entity);
            s << "  0\nLINE\n"
              << "  8\n" << line.layer() << "\n"
              << " 10\n" << line.start().x()      << "\n"
              << " 20\n" << dxfY(line.start().y()) << "\n"
              << " 30\n0.0\n"
              << " 11\n" << line.end().x()         << "\n"
              << " 21\n" << dxfY(line.end().y())   << "\n"
              << " 31\n0.0\n";
            break;
        }

        case EntityType::Circle: {
            const auto& circle = static_cast<const CircleEntity&>(*entity);
            s << "  0\nCIRCLE\n"
              << "  8\n" << circle.layer() << "\n"
              << " 10\n" << circle.center().x()      << "\n"
              << " 20\n" << dxfY(circle.center().y()) << "\n"
              << " 30\n0.0\n"
              << " 40\n" << circle.radius() << "\n";
            break;
        }

        case EntityType::Arc: {
            const auto& arc = static_cast<const ArcEntity&>(*entity);
            // In DXF, arc angles are CCW from +X in the Y-up coordinate system.
            // We flip Y, which mirrors angles: new_angle = -old_angle (mod 360).
            // Also swap start/end because flipping reverses direction.
            double dxfStart = std::fmod(360.0 - arc.endAngle(),   360.0);
            double dxfEnd   = std::fmod(360.0 - arc.startAngle(), 360.0);
            s << "  0\nARC\n"
              << "  8\n" << arc.layer() << "\n"
              << " 10\n" << arc.center().x()      << "\n"
              << " 20\n" << dxfY(arc.center().y()) << "\n"
              << " 30\n0.0\n"
              << " 40\n" << arc.radius()  << "\n"
              << " 50\n" << dxfStart      << "\n"
              << " 51\n" << dxfEnd        << "\n";
            break;
        }
        }
    }

    s << "  0\nENDSEC\n  0\nEOF\n";
    return true;
}

} // namespace cad
