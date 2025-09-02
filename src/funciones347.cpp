#include "funciones347.h"
#include <random>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iostream>

// Margolus superior: upper left neighbors
std::vector<Celula*> margolus_superior(std::vector<std::vector<Celula*>>& matrix, int x, int y) {
    std::vector<Celula*> vecinos;
    if (y > 0) vecinos.push_back(matrix[x][y - 1]);
    if (x > 0) vecinos.push_back(matrix[x - 1][y]);
    if (x > 0 && y > 0) vecinos.push_back(matrix[x - 1][y - 1]);
    return vecinos;
}

// Margolus inferior: lower right neighbors
std::vector<Celula*> margolus_inferior(std::vector<std::vector<Celula*>>& matrix, int x, int y) {
    std::vector<Celula*> vecinos;
    int rows = matrix.size();
    int cols = matrix[0].size();
    if (y < cols - 1) vecinos.push_back(matrix[x][y + 1]);
    if (x < rows - 1) vecinos.push_back(matrix[x + 1][y]);
    if (x < rows - 1 && y < cols - 1) vecinos.push_back(matrix[x + 1][y + 1]);
    return vecinos;
}

// Choose option based on probability distribution
Celula* choose_option(const std::vector<Celula*>& options, const std::vector<double>& dist_probabilidad) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::discrete_distribution<> d(dist_probabilidad.begin(), dist_probabilidad.end());
    int idx = d(gen);
    return options[idx];
}

// Move oxygen molecules
void move_oxygen(int rows, int cols, std::vector<SitioO2*>& oxygens) {
    for (auto& oxygen : oxygens) {
        if (oxygen->getPosicion()[0] < rows - 1)
            oxygen->setPosicion({oxygen->getPosicion()[0] + 1, oxygen->getPosicion()[1]});
        else
            oxygen->setPosicion({0, oxygen->getPosicion()[1]});
        if (oxygen->getPosicion()[1] < cols - 1)
            oxygen->setPosicion({oxygen->getPosicion()[0], oxygen->getPosicion()[1] + 1});
        else
            oxygen->setPosicion({oxygen->getPosicion()[0], 0});
    }
}

// Create O2 molecules
std::vector<SitioO2*> create_o2(int rows, int cols, double percent_O2, int depth) {
    std::vector<SitioO2*> lista_o2;
    int total_O2 = static_cast<int>(percent_O2 * (rows * (cols / 2) + depth));
    std::vector<int> indices(rows * (cols / 2) + depth);
    std::iota(indices.begin(), indices.end(), 0);
    std::random_shuffle(indices.begin(), indices.end());
    indices.resize(total_O2);
    for (int idx : indices) {
        int row = idx / ((cols / 2) + depth);
        int col = idx % ((cols / 2) + depth);
        lista_o2.push_back(new SitioO2("Oxigeno-" + std::to_string(idx), Color::CELESTE, "O2", {row, col}));
    }
    return lista_o2;
}

// Fill matrix with O2
void fill_matrix_with_O2(int rows, int cols, std::vector<std::vector<Celula*>>& matriz, double percent_O2, int depth) {
    int total_O2 = static_cast<int>(percent_O2 * (rows * (cols / 2) + depth));
    std::vector<int> indices(rows * (cols / 2) + depth);
    std::iota(indices.begin(), indices.end(), 0);
    std::random_shuffle(indices.begin(), indices.end());
    indices.resize(total_O2);
    for (int idx : indices) {
        int row = idx / ((cols / 2) + depth);
        int col = idx % ((cols / 2) + depth);
        matriz[row][col] = new SitioO2("Oxigeno", Color::CELESTE, "O2", {row, col});
    }
}

// Update oxygens in matrix
void update_oxygens(int rows, int cols, std::vector<std::vector<Celula*>>& matriz, double percent_O2, int depth) {
    int total_O2 = static_cast<int>(percent_O2 * (rows * (cols / 2) + depth));
    std::vector<int> indices(rows * (cols / 2) + depth);
    std::iota(indices.begin(), indices.end(), 0);
    std::random_shuffle(indices.begin(), indices.end());
    indices.resize(total_O2);
    for (int idx : indices) {
        int row = idx / ((cols / 2) + depth);
        int col = idx % ((cols / 2) + depth);
        matriz[row][col] = new SitioO2("Oxigeno", Color::CELESTE, "O2", {row, col});
    }
}

// Fill lower half of grid with metals
void mitad_inferior(std::vector<std::vector<Celula*>>& gameState, int nxC, int nyC, int& Fe_actual, int& Ni_actual, int& Cr_actual, double percent_Fe_inicial, double percent_Cr_inicial) {
    int total_cells = (nxC * nyC) / 2;
    int cells_per_segment_Fe = static_cast<int>(total_cells * percent_Fe_inicial);
    int cells_per_segment_Cr = static_cast<int>(total_cells * percent_Cr_inicial);
    std::vector<std::pair<int, int>> coordinates;
    for (int y = nyC / 2; y < nyC; ++y)
        for (int x = 0; x < nxC; ++x)
            coordinates.push_back({x, y});
    std::random_shuffle(coordinates.begin(), coordinates.end());
    std::vector<std::pair<int, int>> selected_cells_Fe(coordinates.begin(), coordinates.begin() + cells_per_segment_Fe);
    std::vector<std::pair<int, int>> selected_cells_Ni(coordinates.begin() + cells_per_segment_Fe, coordinates.begin() + cells_per_segment_Fe + cells_per_segment_Cr);
    std::vector<std::pair<int, int>> selected_cells_Cr(coordinates.begin() + cells_per_segment_Fe + cells_per_segment_Cr, coordinates.end());
    for (auto& xy : selected_cells_Fe) {
        gameState[xy.first][xy.second] = new SitioFe("Metal", Color::GRIS, "Fe", {});
        Fe_actual++;
    }
    for (auto& xy : selected_cells_Cr) {
        gameState[xy.first][xy.second] = new SitioCr("Cromo", Color::FUXIA, "Cr", {});
        Cr_actual++;
    }
    for (auto& xy : selected_cells_Ni) {
        gameState[xy.first][xy.second] = new SitioNi("Niquel", Color::AMARILLO, "Ni", {});
        Ni_actual++;
    }
}

// Fill upper half of grid with salt
void mitad_superior(std::vector<std::vector<Celula*>>& gameState, int nxC, int nyC) {
    for (int y = 0; y < nyC / 2; ++y)
        for (int x = 0; x < nxC; ++x)
            gameState[x][y] = new Celula("Sal solar", Color::BLANCO, "S_site", {});
}

// Add oxygen molecule
void add_oxigen(std::vector<SitioO2*>& oxygens, int nyC) {
    int idx = rand() % nyC;
    oxygens.push_back(new SitioO2("Oxigeno-" + std::to_string(idx), Color::CELESTE, "O2", {idx, 0}));
}

// Von Burrows neighbor selection
Celula* von_burrows(const std::vector<Celula*>& lista_vecinos) {
    if (lista_vecinos.empty()) throw std::runtime_error("La lista de vecinos no puede estar vacia.");
    int idx = rand() % lista_vecinos.size();
    return lista_vecinos[idx];
}

// Diffusion probability for O2
Celula* probabilidad_difusion_o2(const std::vector<Celula*>& lista_vecinos, double probabilidad_difusion) {
    double pd0 = 1.0, pd1 = 0.8, pd2 = 0.6, pd3 = 0.4, pd4 = 0.2;
    std::vector<double> weights;
    if (probabilidad_difusion <= pd0 && probabilidad_difusion > pd1)
        weights = std::vector<double>(lista_vecinos.size(), pd0);
    else if (probabilidad_difusion <= pd1 && probabilidad_difusion > pd2)
        weights = std::vector<double>(lista_vecinos.size(), pd1);
    else if (probabilidad_difusion <= pd2 && probabilidad_difusion > pd3)
        weights = std::vector<double>(lista_vecinos.size(), pd2);
    else if (probabilidad_difusion <= pd3 && probabilidad_difusion > pd4)
        weights = std::vector<double>(lista_vecinos.size(), pd3);
    else
        weights = std::vector<double>(lista_vecinos.size(), pd4);
    return choose_option(lista_vecinos, weights);
}

// Save cumulative results to Excel (stub)
std::string save_cumulative_results(const std::vector<std::vector<int>>& contadores_acumulados, int tiempo, const std::string& fecha_archivo) {
    // This is a stub. Use a C++ Excel library for real implementation.
    std::string filename = "elementos_acumulados_step-" + std::to_string(tiempo) + "_" + fecha_archivo + ".xlsx";
    std::ofstream file(filename);
    if (!file.is_open()) return "";
    file << "Fe,Cr,Ni,FeO,Cr2O3,NiO\n";
    for (const auto& row : contadores_acumulados) {
        for (size_t i = 0; i < row.size(); ++i) {
            file << row[i];
            if (i + 1 < row.size()) file << ",";
        }
        file << "\n";
    }
    file.close();
    return filename;
}

// Write simulation results to CSV
void write_to_csv(const std::string& filename, int current_step, double percent_O2_actual, double percent_Fe_actual,
                  double percent_FeO_actual, double percent_Fe2O3_actual, double percent_Cr_actual,
                  double percent_Cr2O3_actual, double percent_Ni_actual, double percent_NiO_actual,
                  int max_depth, int FeO_depth, int Fe2O3_depth, int Cr2O3_depth, int NiO_depth,
                  int Fe_actual, int Cr_actual, int Ni_actual) {
    std::ofstream outfile(filename, std::ios::app);
    if (!outfile.is_open()) return;
    outfile << current_step << "," << percent_O2_actual << "," << percent_Fe_actual << "," << percent_FeO_actual << "," << percent_Fe2O3_actual << "," << percent_Cr_actual << "," << percent_Cr2O3_actual << "," << percent_Ni_actual << "," << percent_NiO_actual << "," << max_depth << "," << FeO_depth << "," << Fe2O3_depth << "," << Cr2O3_depth << "," << NiO_depth << "," << Fe_actual << "," << Cr_actual << "," << Ni_actual << "\n";
    outfile.close();
}

// Create log file
std::string create_log(const std::string& filename, const std::string& fecha_archivo) {
    std::string output_dir = "logs/" + fecha_archivo;
    std::string filepath = output_dir + "/" + filename;
    std::ofstream outfile(filepath);
    if (!outfile.is_open()) return "";
    outfile << "step,O2,Fe,FeO,Fe2O3,Cr,Cr2O3,Ni,NiO,Max Depth,FeO Depth,Fe2O3 Depth,Cr2O3 Depth,NiO Depth,Fe acumulado,Cr acumulado,Ni acumulado\n";
    outfile.close();
    return filepath;
}
