#ifndef TRANSFERFUNCTION_H
#define TRANSFERFUNCTION_H

// Klasse TransferFunction:
// Speichert die Parameter einer Übertragungsfunktion
// erster Ordnung.
class TransferFunction
{
public:
    TransferFunction();

    // Legt die Parameter der Übertragungsfunktion fest.
    void setK(double value);
    void setT1(double value);
    void setT2(double value);

    // Stellt die Parameter der Übertragungsfunktion bereit.
    double getK() const;
    double getT1() const;
    double getT2() const;

private:
    // Parameter der Übertragungsfunktion.
    double K;
    double T1;
    double T2;
};

#endif // TRANSFERFUNCTION_H
