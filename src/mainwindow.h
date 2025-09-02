#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QAction>
#include <QCheckBox>
#include <QPushButton>
#include <QLabel>
#include <QTableWidget>
#include <QColor>
#include <QFileDialog>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <vector>
#include "modelo347.h"
#include "funciones347.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void initializeAutomaton();
    void updateDisplay();

private slots:
    void onOpenFile();
    void onSaveReport();
    void onExit();
    void onStartSimulation();
    void onToggleLog(bool checked);
    void onConfigColor();
    void onConfigConcentration();
    void onShowMatrix();
    void onAbout();

private:
    void createMenu();
    void createComponents();
    void setupCanvas();
    void updateColors(const std::string& sitio_name, const QColor& color);
    void updateConcentration(const std::string& sitio_name, double value);

    // Automaton parameters
    int width;
    int height;
    int nxC;
    int nyC;
    double percent_Fe_inicial;
    double percent_Cr_inicial;
    double percent_Ni_inicial;
    double percent_O2;
    int tiempo_total;
    int tiempo_medicion;
    bool enable_log;
    bool enable_stats;

    // Automaton state
    std::vector<std::vector<Celula*>> gameState;
    std::vector<SitioO2*> oxygens;
    std::vector<std::vector<int>> contadores_acumulados;

    // UI elements
    QWidget *centralWidget;
    QTableWidget *tableWidget;
    QLabel *statusLabel;
    QCheckBox *logCheckBox;
    QMenuBar *menuBar;
};

#endif // MAINWINDOW_H
