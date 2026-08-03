#include "mainwindow.h"
#include "ui_mainwindow.h"

// Initialisiert das Hauptfenster und die grafische Benutzeroberfläche.
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Legt den Fenstertitel fest.
    setWindowTitle("Bode-Diagram-Viewer");

    // Initialisiert den PlotManager mit den Diagrammbereichen.
    plotManager = new PlotManager(ui->groupBoxMagnitude, ui->groupBoxPhase);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Liest die Eingaben aus der Benutzeroberfläche
// und übergibt sie an die entsprechenden Klassen.
void MainWindow::readUserInput()
{
    const double K = ui->lineEditK->text().toDouble();
    const double T1 = ui->lineEditT1->text().toDouble();
    const double T2 = ui->lineEditT2->text().toDouble();
    const double fMin = ui->lineEditFmin->text().toDouble();
    const double fMax = ui->lineEditFmax->text().toDouble();

    transferFunction.setK(K);
    transferFunction.setT1(T1);
    transferFunction.setT2(T2);

    bodeCalculator.setFMin(fMin);
    bodeCalculator.setFMax(fMax);
}

void MainWindow::on_pushButtonCalculate_clicked()
{
    // Liest die Benutzereingaben ein und startet die Berechnungen.
    readUserInput();
    bodeCalculator.calculate(transferFunction);
    stabilityAnalyzer.calculateMargins(transferFunction);

    // Liest die berechneten Stabilitätsreserven aus.
    const double phaseMargin = stabilityAnalyzer.getPhaseMargin();
    const double gainMargin = stabilityAnalyzer.getGainMargin();

    // Zeigt die Phasenreserve an.
    if (std::isnan(phaseMargin))
    {
        ui->lineEditPhaseMargin->setText("NaN");
    }
    else
    {
        ui->lineEditPhaseMargin->setText(QString::number(phaseMargin, 'f', 2));
    }

    // Zeigt die Verstärkungsreserve an.
    if (std::isinf(gainMargin))
    {
        ui->lineEditGainMargin->setText("∞");
    }
    else
    {
        ui->lineEditGainMargin->setText(QString::number(gainMargin, 'f', 2));
    }

    // Aktualisiert die Diagramme.
    plotManager->plotMagnitude(bodeCalculator.getFrequencies(), bodeCalculator.getMagnitudeDb());
    plotManager->plotPhase(bodeCalculator.getFrequencies(), bodeCalculator.getPhase());
}

void MainWindow::on_pushButtonExport_clicked()
{
    // Liest das ausgewählte Exportformat aus.
    const QString format = ui->comboBoxExportFormat->currentText();

    // Exportiert das Diagramm im gewählten Dateiformat.
    if (format == "PNG")
    {
        exportManager.exportPng(ui->widgetPlots);
    }
    else if (format == "PDF")
    {
        exportManager.exportPdf(ui->widgetPlots);
    }
}



