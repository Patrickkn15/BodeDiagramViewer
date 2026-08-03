#ifndef PLOTMANAGER_H
#define PLOTMANAGER_H

#include <vector>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QLogValueAxis>
#include <QWidget>

// Klasse PlotManager:
// Erstellt und aktualisiert die Magnituden- und Phasendiagramme
// anhand der berechneten Daten.
class PlotManager
{
public:
    // Erstellt die Diagrammansichten im MainWindow.
    PlotManager(QWidget *magnitudeContainer, QWidget *phaseContainer);

    // Aktualisiert die Diagramme mit den berechneten Werten.
    void plotMagnitude(const std::vector<double> &frequencies, const std::vector<double> &magnitudeDb);
    void plotPhase(const std::vector<double> &frequencies, const std::vector<double> &phase);

private:
    // Diagramme und zugehörige Diagrammansichten.
    QChart *magnitudeChart;
    QChart *phaseChart;

    QChartView *magnitudeChartView;
    QChartView *phaseChartView;
};

#endif // PLOTMANAGER_H
