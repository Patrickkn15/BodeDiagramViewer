#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "transferfunction.h"
#include "bodecalculator.h"
#include "plotmanager.h"
#include "stabilityanalyzer.h"
#include "exportmanager.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


// Klasse MainWindow:
// Stellt die grafische Benutzeroberfläche bereit und
// koordiniert die Zusammenarbeit aller Programmklassen.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // Funktionen, die beim Betätigen der Schaltflächen ausgeführt werden.
    void on_pushButtonCalculate_clicked();
    void on_pushButtonExport_clicked();

private:
    // Zugriff auf die Elemente der grafischen Benutzeroberfläche.
    Ui::MainWindow *ui;

    // Liest die Eingaben der grafischen Benutzeroberfläche aus.
    void readUserInput();

    // Verwendete Programmkomponenten.
    TransferFunction transferFunction;
    BodeCalculator bodeCalculator;
    PlotManager *plotManager;
    StabilityAnalyzer stabilityAnalyzer;
    ExportManager exportManager;
};
#endif // MAINWINDOW_H
