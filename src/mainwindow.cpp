#include "mainwindow.h"
#include <QMenu>
#include <QMenuBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QColorDialog>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      width(800), height(800), nxC(20), nyC(20),
      percent_Fe_inicial(0.5), percent_Cr_inicial(0.5), percent_Ni_inicial(0.5), percent_O2(0.5),
      tiempo_total(100), tiempo_medicion(1), enable_log(false), enable_stats(false)
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    createMenu();
    createComponents();
    setupCanvas();
    initializeAutomaton();
}

MainWindow::~MainWindow() {
    // Clean up dynamically allocated cells
    for (auto& row : gameState) {
        for (auto* cell : row) {
            delete cell;
        }
    }
    for (auto* o2 : oxygens) {
        delete o2;
    }
}

void MainWindow::createMenu() {
    menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    QMenu *fileMenu = menuBar->addMenu(tr("Archivo"));
    QAction *openAct = fileMenu->addAction(tr("Abrir"));
    QAction *saveAct = fileMenu->addAction(tr("Guardar reporte"));
    QAction *exitAct = fileMenu->addAction(tr("Salir"));
    connect(openAct, &QAction::triggered, this, &MainWindow::onOpenFile);
    connect(saveAct, &QAction::triggered, this, &MainWindow::onSaveReport);
    connect(exitAct, &QAction::triggered, this, &MainWindow::onExit);

    QMenu *toolsMenu = menuBar->addMenu(tr("Herramientas"));
    QAction *colorAct = toolsMenu->addAction(tr("Colores"));
    QAction *concAct = toolsMenu->addAction(tr("Concentraciones Elementos"));
    QAction *matrixAct = toolsMenu->addAction(tr("Crear Matriz"));
    QAction *startAct = toolsMenu->addAction(tr("Iniciar simulación"));
    logCheckBox = new QCheckBox(tr("Habilitar Log"), this);
    QWidgetAction *logAction = new QWidgetAction(this);
    logAction->setDefaultWidget(logCheckBox);
    toolsMenu->addAction(logAction);
    connect(colorAct, &QAction::triggered, this, &MainWindow::onConfigColor);
    connect(concAct, &QAction::triggered, this, &MainWindow::onConfigConcentration);
    connect(matrixAct, &QAction::triggered, this, &MainWindow::onShowMatrix);
    connect(startAct, &QAction::triggered, this, &MainWindow::onStartSimulation);
    connect(logCheckBox, &QCheckBox::toggled, this, &MainWindow::onToggleLog);

    QMenu *helpMenu = menuBar->addMenu(tr("Ayuda"));
    QAction *aboutAct = helpMenu->addAction(tr("Acerca de"));
    connect(aboutAct, &QAction::triggered, this, &MainWindow::onAbout);
}

void MainWindow::createComponents() {
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    statusLabel = new QLabel(tr("Bienvenido a la simulación de corrosión"), this);
    mainLayout->addWidget(statusLabel);
    tableWidget = new QTableWidget(nxC, nyC, this);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    mainLayout->addWidget(tableWidget);
}

void MainWindow::setupCanvas() {
    // For now, use QTableWidget as the grid display
    updateDisplay();
}

void MainWindow::initializeAutomaton() {
    gameState.resize(nxC, std::vector<Celula*>(nyC, nullptr));
    mitad_superior(gameState, nxC, nyC);
    int Fe_actual = 0, Ni_actual = 0, Cr_actual = 0;
    mitad_inferior(gameState, nxC, nyC, Fe_actual, Ni_actual, Cr_actual, percent_Fe_inicial, percent_Cr_inicial);
    oxygens = create_o2(nxC, nyC, percent_O2);
    updateDisplay();
}

void MainWindow::updateDisplay() {
    for (int x = 0; x < nxC; ++x) {
        for (int y = 0; y < nyC; ++y) {
            Celula* cell = gameState[x][y];
            if (cell) {
                tableWidget->setItem(x, y, new QTableWidgetItem(QString::fromStdString(cell->getSitio())));
            } else {
                tableWidget->setItem(x, y, new QTableWidgetItem(""));
            }
        }
    }
}

void MainWindow::onOpenFile() {
    QString fileName = QFileDialog::getOpenFileName(this, tr("Abrir archivo"), "", tr("Archivos CSV (*.csv);;Archivos TXT (*.txt)"));
    if (!fileName.isEmpty()) {
        statusLabel->setText(tr("Archivo abierto: %1").arg(fileName));
    }
}

void MainWindow::onSaveReport() {
    QMessageBox::information(this, tr("Guardar reporte"), tr("Funcionalidad de guardar reporte no implementada."));
}

void MainWindow::onExit() {
    close();
}

void MainWindow::onStartSimulation() {
    QMessageBox::information(this, tr("Simulación"), tr("Funcionalidad de simulación no implementada."));
}

void MainWindow::onToggleLog(bool checked) {
    enable_log = checked;
    statusLabel->setText(tr("Log %1").arg(checked ? "habilitado" : "deshabilitado"));
}

void MainWindow::onConfigColor() {
    QColor color = QColorDialog::getColor(Qt::white, this, tr("Selecciona un color"));
    if (color.isValid()) {
        updateColors("Fe", color);
    }
}

void MainWindow::onConfigConcentration() {
    QMessageBox::information(this, tr("Concentraciones"), tr("Funcionalidad de configuración de concentraciones no implementada."));
}

void MainWindow::onShowMatrix() {
    updateDisplay();
}

void MainWindow::onAbout() {
    QMessageBox::about(this, tr("Acerca de"), tr("Aplicación de Análisis de corrosión de estanques de sales fundidas\n\nCopyright © 2023 Andrés Alvear, Juan Carlos Reinoso. All rights reserved.\n\nUniversidad de Antofagasta, Chile."));
}

void MainWindow::updateColors(const std::string& sitio_name, const QColor& color) {
    // Example: update color for Fe cells
    for (int x = 0; x < nxC; ++x) {
        for (int y = 0; y < nyC; ++y) {
            Celula* cell = gameState[x][y];
            if (cell && cell->getSitio() == sitio_name) {
                // This is a stub. You can extend Celula to store QColor or RGB and update here.
            }
        }
    }
    updateDisplay();
}

void MainWindow::updateConcentration(const std::string& sitio_name, double value) {
    // This is a stub for concentration update logic
}
