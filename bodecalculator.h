#ifndef BODECALCULATOR_H
#define BODECALCULATOR_H

#include "transferfunction.h"

#include <vector>

// Klasse BodeCalculator:
// Berechnet die Frequenzwerte sowie Magnitude und Phase
// einer Übertragungsfunktion erster Ordnung.
class BodeCalculator
{
public:
    BodeCalculator();

    // Legt den zu berechnenden Frequenzbereich fest.
    void setFMin(double value);
    void setFMax(double value);

    // Führt die vollständige Berechnung des Bode-Diagramms durch.
    void calculate(const TransferFunction &transferFunction);

    // Stellt die berechneten Ergebnisse für andere Klassen bereit.
    const std::vector<double> &getFrequencies() const;
    const std::vector<double> &getOmega() const;
    const std::vector<double> &getMagnitude() const;
    const std::vector<double> &getMagnitudeDb() const;
    const std::vector<double> &getPhase() const;

private:
    // Interne Variablen zur Speicherung der Berechnungsparameter.
    double fMin;
    double fMax;
    // Anzahl der Frequenzpunkte.
    int fSize = 10000;

    std::vector<double> frequencies;
    std::vector<double> omega;
    std::vector<double> phase;
    std::vector<double> magnitude;
    std::vector<double> magnitudeDb;
};

#endif // BODECALCULATOR_H
