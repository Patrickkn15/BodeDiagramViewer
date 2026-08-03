#include "bodecalculator.h"
#include "transferfunction.h"

#include <cmath>

BodeCalculator::BodeCalculator()
{
}

void BodeCalculator::setFMin(double value)
{
    fMin = value;
}

void BodeCalculator::setFMax(double value)
{
    fMax = value;
}

void BodeCalculator::calculate(const TransferFunction &transferFunction)
{
    // Löscht zuvor berechnete Werte für eine neue Berechnung.
    frequencies.clear();
    omega.clear();
    magnitude.clear();
    magnitudeDb.clear();
    phase.clear();

    // Übernimmt die Parameter der Übertragungsfunktion.
    const double K = transferFunction.getK();
    const double T1 = transferFunction.getT1();
    const double T2 = transferFunction.getT2();

    const double pi = 3.141592653589793;

    // Berechnet Magnitude und Phase für jeden Frequenzpunkt und speichert
    // die Ergebnisse in den entsprechenden Vektoren.
    for (int index = 0; index < fSize; ++index)
    {
        // Erzeugt logarithmisch verteilte Frequenzwerte.
        const double logFrequency = std::log10(fMin) + ((std::log10(fMax) - std::log10(fMin)) / (fSize - 1)) * index;
        const double bodeFrequency = std::pow(10, logFrequency);
        frequencies.push_back(bodeFrequency);

        // Umrechnung der Frequenz in die Kreisfrequenz.
        const double bodeOmega = 2 * pi * bodeFrequency;
        omega.push_back(bodeOmega);

        // Berechnung des Betrags der Übertragungsfunktion.
        const double bodeMagnitude = K * (std::sqrt(1 + std::pow(bodeOmega * T1, 2))) / (std::sqrt(1 + std::pow(bodeOmega * T2, 2)));
        magnitude.push_back(bodeMagnitude);

        // Umrechnung des Betrags in Dezibel.
        const double bodeMagnitudeDb = 20 * std::log10(bodeMagnitude);
        magnitudeDb.push_back(bodeMagnitudeDb);

        // Berechnung der Phase in Grad.
        const double bodePhase = (std::atan(bodeOmega * T1) - std::atan(bodeOmega * T2)) * 180 / pi;
        phase.push_back(bodePhase);
    }
}

const std::vector<double> &BodeCalculator::getFrequencies() const
{
    return frequencies;
}

const std::vector<double> &BodeCalculator::getOmega() const
{
    return omega;
}

const std::vector<double> &BodeCalculator::getMagnitude() const
{
    return magnitude;
}

const std::vector<double> &BodeCalculator::getMagnitudeDb() const
{
    return magnitudeDb;
}

const std::vector<double> &BodeCalculator::getPhase() const
{
    return phase;
}

