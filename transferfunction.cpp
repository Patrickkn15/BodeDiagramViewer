#include "transferfunction.h"

// Initialisiert alle Parameter mit 0.
TransferFunction::TransferFunction()
    : K(0), T1(0), T2(0)
{
}

// Speichert den Verstärkungsfaktor.
void TransferFunction::setK(double value)
{
    K = value;
}

// Speichert die Zeitkonstante T1.
void TransferFunction::setT1(double value)
{
    T1 = value;
}

// Speichert die Zeitkonstante T2.
void TransferFunction::setT2(double value)
{
    T2 = value;
}

double TransferFunction::getK() const
{
    return K;
}

double TransferFunction::getT1() const
{
    return T1;
}

double TransferFunction::getT2() const
{
    return T2;
}


