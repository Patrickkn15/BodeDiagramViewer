#ifndef STABILITYANALYZER_H
#define STABILITYANALYZER_H

#include "transferfunction.h"

// Klasse StabilityAnalyzer:
// Berechnet die Phasen- und Verstärkungsreserve
// der Übertragungsfunktion.
class StabilityAnalyzer
{
public:
    StabilityAnalyzer();

    // Stellt die berechneten Stabilitätsreserven bereit.
    double getGainMargin() const;
    double getPhaseMargin() const;

    // Berechnet die Stabilitätsreserven der Übertragungsfunktion.
    void calculateMargins(const TransferFunction &transferFunction);

private:
    // Berechnete Stabilitätsreserven.
    double phaseMargin;
    double gainMargin;
};

#endif // STABILITYANALYZER_H
