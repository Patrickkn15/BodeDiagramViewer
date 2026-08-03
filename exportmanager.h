#ifndef EXPORTMANAGER_H
#define EXPORTMANAGER_H

#include <QWidget>

// Klasse ExportManager:
// Ermöglicht den Export der in der GUI dargestellten Bode-Diagramme
// als PNG- oder PDF-Datei.
class ExportManager
{
public:
    ExportManager();

    // Exportiert die Diagramme als PNG- oder PDF-Datei.
    bool exportPng(QWidget *plotWidget);
    bool exportPdf(QWidget *plotWidget);
};

#endif // EXPORTMANAGER_H
