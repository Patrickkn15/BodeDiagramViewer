#include "plotmanager.h"

#include <QVBoxLayout>

// Initialisiert die Diagramme und fügt sie in die Benutzeroberfläche ein.
PlotManager::PlotManager(QWidget *magnitudeContainer, QWidget *phaseContainer)
{
    // Erstellt die Diagramme.
    magnitudeChart = new QChart();
    phaseChart = new QChart();

    // Blendet die Legende aus.
    magnitudeChart->legend()->hide();
    phaseChart->legend()->hide();

    // Erstellt die Diagrammansichten.
    magnitudeChartView = new QChartView(magnitudeChart, magnitudeContainer);
    phaseChartView = new QChartView(phaseChart, phaseContainer);

    // Fügt die Diagrammanischten in die entsprechenden Container ein.
    QVBoxLayout *magnitudeLayout = new QVBoxLayout(magnitudeContainer);
    magnitudeLayout->addWidget(magnitudeChartView);

    QVBoxLayout *phaseLayout = new QVBoxLayout(phaseContainer);
    phaseLayout->addWidget(phaseChartView);
}

void PlotManager::plotMagnitude(const std::vector<double> &frequencies, const std::vector<double> &magnitudeDb)
{
    // Entfernt die vorherige Datenreihe aus dem Diagramm.
    magnitudeChart->removeAllSeries();

    // Entfernt die zuvor verwendeten Diagrammachsen.
    const QList<QAbstractAxis*> oldAxes = magnitudeChart->axes();

    for (QAbstractAxis *axis : oldAxes)
    {
        magnitudeChart->removeAxis(axis);
        delete axis;
    }

    // Erstellt eine neue Datenreihe für die Magnitude.
    QLineSeries *series = new QLineSeries();
    series->setPointsVisible(false);

    // Überträgt die berechneten Werte in die Datenreihe.
    for (std::size_t index = 0; index < frequencies.size(); ++index)
    {
        series->append(frequencies[index], magnitudeDb[index]);
    }

    // Fügt die Datenreihe dem Diagramm hinzu.
    magnitudeChart->addSeries(series);
    magnitudeChart->createDefaultAxes();

    // Entfernt die automatisch erzeugten Standardachsen.
    const QList<QAbstractAxis*> horizontalAxes = magnitudeChart->axes(Qt::Horizontal);
    const QList<QAbstractAxis*> verticalAxes = magnitudeChart->axes(Qt::Vertical);

    QAbstractAxis *defaultAxisX = horizontalAxes.first();
    QAbstractAxis *defaultAxisY = verticalAxes.first();

    magnitudeChart->removeAxis(defaultAxisX);
    delete defaultAxisX;

    // Erstellt und konfiguriert die logarithmische Frequenzachse
    // und beschriftet die Magnitudenachse.
    QLogValueAxis *axisX = new QLogValueAxis();

    axisX->setRange(frequencies.front(), frequencies.back());
    axisX->setTitleText("[Hz]");
    defaultAxisY->setTitleText("[dB]");

    // Fügt die Achse dem Diagramm hinzu und verbindet sie mit der Datenreihe.
    magnitudeChart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
}

void PlotManager::plotPhase(const std::vector<double> &frequencies, const std::vector<double> &phase)
{
    // Entfernt die vorherige Datenreihe aus dem Diagramm.
    phaseChart->removeAllSeries();

    // Entfernt die zuvor verwendeten Diagrammachsen.
    const QList<QAbstractAxis*> oldAxes = phaseChart->axes();

    for (QAbstractAxis *axis : oldAxes)
    {
        phaseChart->removeAxis(axis);
        delete axis;
    }

    // Erstellt eine neue Datenreihe für die Phase.
    QLineSeries *series = new QLineSeries();
    series->setPointsVisible(false);

    // Überträgt die berechneten Werte in die Datenreihe.
    for (std::size_t index = 0; index < frequencies.size(); ++index)
    {
        series->append(frequencies[index], phase[index]);
    }

    // Fügt die Datenreihe dem Diagramm hinzu.
    phaseChart->addSeries(series);
    phaseChart->createDefaultAxes();

    // Entfernt die automatisch erzeugten Standardachsen.
    const QList<QAbstractAxis*> horizontalAxes = phaseChart->axes(Qt::Horizontal);
    const QList<QAbstractAxis*> verticalAxes = phaseChart->axes(Qt::Vertical);

    QAbstractAxis *defaultAxisX = horizontalAxes.first();
    QAbstractAxis *defaultAxisY = verticalAxes.first();

    phaseChart->removeAxis(defaultAxisX);
    delete defaultAxisX;

    // Erstellt und konfiguriert die logarithmsiche Frequenzachse
    // und beschriftet die Phasenachse.
    QLogValueAxis *axisX = new QLogValueAxis();

    axisX->setRange(frequencies.front(), frequencies.back());
    axisX->setTitleText("[Hz]");
    defaultAxisY->setTitleText("[°]");

    // Fügt die Achse dem Diagramm hinzu und verbindet sie mit der Datenreihe.
    phaseChart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
}