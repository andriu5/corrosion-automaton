#ifndef FUNCIONES347_H
#define FUNCIONES347_H

#include <vector>
#include <string>
#include <map>
#include "modelo347.h"

// Margolus neighborhood selection
std::vector<Celula*> margolus_superior(std::vector<std::vector<Celula*>>& matrix, int x, int y);
std::vector<Celula*> margolus_inferior(std::vector<std::vector<Celula*>>& matrix, int x, int y);

// Choose option based on probability distribution
Celula* choose_option(const std::vector<Celula*>& options, const std::vector<double>& dist_probabilidad);

// Move oxygen molecules
void move_oxygen(int rows, int cols, std::vector<SitioO2*>& oxygens);

// Create O2 molecules
std::vector<SitioO2*> create_o2(int rows, int cols, double percent_O2, int depth = 0);

// Fill matrix with O2
void fill_matrix_with_O2(int rows, int cols, std::vector<std::vector<Celula*>>& matriz, double percent_O2, int depth = 0);

// Update oxygens in matrix
void update_oxygens(int rows, int cols, std::vector<std::vector<Celula*>>& matriz, double percent_O2, int depth = 0);

// Fill lower half of grid with metals
void mitad_inferior(std::vector<std::vector<Celula*>>& gameState, int nxC, int nyC, int& Fe_actual, int& Ni_actual, int& Cr_actual, double percent_Fe_inicial, double percent_Cr_inicial);

// Fill upper half of grid with salt
void mitad_superior(std::vector<std::vector<Celula*>>& gameState, int nxC, int nyC);

// Add oxygen molecule
void add_oxigen(std::vector<SitioO2*>& oxygens, int nyC);

// Von Burrows neighbor selection
Celula* von_burrows(const std::vector<Celula*>& lista_vecinos);

// Diffusion probability for O2
Celula* probabilidad_difusion_o2(const std::vector<Celula*>& lista_vecinos, double probabilidad_difusion);

// Save cumulative results to Excel
std::string save_cumulative_results(const std::vector<std::vector<int>>& contadores_acumulados, int tiempo, const std::string& fecha_archivo);

// Write simulation results to CSV
void write_to_csv(const std::string& filename, int current_step, double percent_O2_actual, double percent_Fe_actual,
                  double percent_FeO_actual, double percent_Fe2O3_actual, double percent_Cr_actual,
                  double percent_Cr2O3_actual, double percent_Ni_actual, double percent_NiO_actual,
                  int max_depth, int FeO_depth, int Fe2O3_depth, int Cr2O3_depth, int NiO_depth,
                  int Fe_actual, int Cr_actual, int Ni_actual);

// Create log file
std::string create_log(const std::string& filename, const std::string& fecha_archivo);

#endif // FUNCIONES347_H
