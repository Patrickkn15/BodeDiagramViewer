#include "stabilityanalyzer.h"
#include "transferfunction.h"

#include <cmath>
#include <limits>

StabilityAnalyzer::StabilityAnalyzer()
    : phaseMargin(0), gainMargin(0)
{
}

double StabilityAnalyzer::getGainMargin() const
{
    return gainMargin;
}

double StabilityAnalyzer::getPhaseMargin() const
{
    return phaseMargin;
}

void StabilityAnalyzer::calculateMargins(const TransferFunction &transferFunction)
{
    // Legt den Wert für eine nicht bestimmbare Phasenreserve fest.
    const double nanValue = std::numeric_limits<double>::quiet_NaN();

    // Übernimmt die Parameter der Übertragungsfunktion.
    const double K = transferFunction.getK();
    const double T1 = transferFunction.getT1();
    const double T2 = transferFunction.getT2();

    const double pi = 3.141592653589793;

    // Die Phase erreicht bei der unterstützten Übertragungsfunktion keine -180°.
    // Daher ist die Verstärkungsreserve unendlich.
    gainMargin = std::numeric_limits<double>::infinity();

    // Berechnet Zähler und Nenner zur Bestimmung
    // der Amplitudendurchtrittsfrequenz.
    const double numerator = 1 - K * K;
    const double denominator = K * K * T1 * T1 - T2 * T2;

    if (denominator != 0)
    {
        // Bestimmt den Ausdruck unter der Wurzel.
        const double radicand = numerator / denominator;

        if (radicand >= 0)
        {
            // Berechnet die Kreisfrequenz des Amplitudendurchtritts.
            const double omegaCross = std::sqrt(radicand);
            // Berechnet die Phase an der Amplitudendurchtrittsfrequenz.
            const double phaseAtCross = (std::atan(omegaCross * T1) - std::atan(omegaCross * T2)) * 180 / pi;
            // Bestimmt die Phasenreserve.
            phaseMargin = 180 + phaseAtCross;

            return;
        }
    }

    // Kennzeichnet die Phasenreserve als nicht bestimmbar.
    phaseMargin = nanValue;
}