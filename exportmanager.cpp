#include "exportmanager.h"

#include <QFileDialog>
#include <QPixmap>
#include <QPdfWriter>
#include <QPainter>
#include <QPageSize>

ExportManager::ExportManager()
{
}

bool ExportManager::exportPng(QWidget *plotWidget)
{
    // Öffnet einen Dialog zum Speichern der PNG-Datei.
    QString fileName = QFileDialog::getSaveFileName(nullptr, "PNG speichern", "", "PNG-Dateien (*.png)");

    // Bricht den Export ab, wenn kein Dateiname angegeben wurde.
    if (fileName.isEmpty())
    {
        return false;
    }

    // Erstellt einen Screenshot des Diagramms und speichert ihn als PNG.
    const QPixmap pixmap = plotWidget->grab();

    return pixmap.save(fileName, "PNG");
}

bool ExportManager::exportPdf(QWidget *plotWidget)
{
    // Öffnet einen Dialog zum Speichern der PDF-Datei.
    QString fileName = QFileDialog::getSaveFileName(nullptr, "PDF speichern", "", "PDF-Dateien (*.pdf)");

    // Bricht den Export ab, wenn kein Dateiname angegeben wurde.
    if (fileName.isEmpty())
    {
        return false;
    }

    // Erstellt einen Screenshot des Diagramms.
    const QPixmap pixmap = plotWidget->grab();

    // Erstellt das PDF-Dokument und legt die Seiteneinstellungen fest.
    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setResolution(300);

    // Initialisiert den Painter zum Zeichnen in das PDF.
    QPainter painter(&pdfWriter);

    // Prüft, ob der Painter erfolgreich initialisiert wurde.
    if (!painter.isActive())
    {
        return false;
    }

    // Berechnet die Zeichenfläche unter Beibehaltung des Seitenverhältnisses.
    const QRect pageRect = pdfWriter.pageLayout().paintRectPixels(pdfWriter.resolution());

    QSize scaledSize = pixmap.size();
    scaledSize.scale(pageRect.size(), Qt::KeepAspectRatio);

    const int x = (pageRect.width() - scaledSize.width()) / 2;
    const int y = 0;
    const QRect targetRect(x, y, scaledSize.width(), scaledSize.height());

    // Zeichnet das Diagramm in das PDF.
    painter.drawPixmap(targetRect, pixmap);
    painter.end();

    return true;
}