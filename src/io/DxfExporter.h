#pragma once
#include <QString>

namespace cad {

class Document;

// Writes a DXF R12 text file (universally compatible).
class DxfExporter {
public:
    [[nodiscard]] bool exportDocument(const Document& doc,
                                      const QString& filePath,
                                      QString& outError) const;
};

} // namespace cad
