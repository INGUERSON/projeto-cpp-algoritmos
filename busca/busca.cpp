/**
 * ============================================================
 * ALGORITMOS DE BUSCA EM C++
 * ============================================================
 * Implementações: Busca Linear, Busca Binária (iterativa e
 *                 recursiva) e Busca por Interpolação
 * Autor: Inguerson Gomes
 * Curso: Análise e Desenvolvimento de Sistemas (ADS)
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// ===== BUSCA LINEAR =====
// Complexidade: O(n) | Funciona em arrays não ordenados
int buscaLinear(const vector<int>& arr, int alvo) {
    for (size_t i = 0; i < arr.size(); i++) {
        if (arr[i] == alvo) return i;
    }
    return -1; // Não encontrado
}

// ===== BUSCA BINÁRIA (ITERATIVA) =====
// Complexidade: O(log n) | Requer array ordenado
int buscaBinaria(const vector<int>& arr, int alvo) {
    int esq = 0;
    int dir = arr.size() - 1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;

        if (arr[meio] == alvo) return meio;
        if (arr[meio] < alvo) esq = meio + 1;
        else dir = meio - 1;
    }

    return -1;
}

// ===== BUSCA BINÁRIA (RECURSIVA) =====
// Complexidade: O(log n) | Requer array ordenado
int buscaBinariaRecursiva(const vector<int>& arr, int alvo, int esq, int dir) {
    if (esq > dir) return -1;

    int meio = esq + (dir - esq) / 2;

    if (arr[meio] == alvo) return meio;
    if (arr[meio] < alvo) return buscaBinariaRecursiva(arr, alvo, meio + 1, dir);
    return buscaBinariaRecursiva(arr, alvo, esq, meio - 1);
}

// ===== BUSCA POR INTERPOLAÇÃO =====
// Complexidade: O(log log n) melhor caso | Requer array ordenado e uniformemente distribuído
int buscaInterpolacao(const vector<int>& arr, int alvo) {
    int esq = 0;
    int dir = arr.size() - 1;

    while (esq <= dir && alvo >= arr[esq] && alvo <= arr[dir]) {
        if (esq == dir) {
            if (arr[esq] == alvo) return esq;
            return -1;
        }

        // Estimar posição usando interpolação linear
        int pos = esq + ((double)(dir - esq) / (arr[dir] - arr[esq])) * (alvo - arr[esq]);

        if (arr[pos] == alvo) return pos;
        if (arr[pos] < alvo) esq = pos + 1;
        else dir = pos - 1;
    }

    return -1;
}

// ===== FUNÇÕES AUXILIARES =====
void imprimirResultado(const string& nome, int resultado, int alvo) {
    if (resultado != -1) {
        cout << "  " << left << setw(30) << nome
             << "Encontrado na posição " << resultado << endl;
    } else {
        cout << "  " << left << setw(30) << nome
             << "Não encontrado" << endl;
    }
}

int main() {
    srand(time(0));

    cout << "============================================================" << endl;
    cout << "   ALGORITMOS DE BUSCA EM C++" << endl;
    cout << "   Autor: Inguerson Gomes | ADS" << endl;
    cout << "============================================================" << endl;
    cout << endl;

    // Criar array ordenado para demonstração
    vector<int> arr = {2, 5, 8, 12, 16, 23, 38, 45, 56, 72, 78, 84, 91, 95, 99};

    cout << "Array: [";
    for (size_t i = 0; i < arr.size(); i++) {
        cout << arr[i];
        if (i < arr.size() - 1) cout << ", ";
    }
    cout << "]" << endl;
    cout << "Tamanho: " << arr.size() << " elementos" << endl;
    cout << endl;

    // Teste 1: Buscar elemento existente
    int alvo1 = 45;
    cout << "--- Buscando o valor " << alvo1 << " ---" << endl;
    imprimirResultado("Busca Linear:", buscaLinear(arr, alvo1), alvo1);
    imprimirResultado("Busca Binária (iterativa):", buscaBinaria(arr, alvo1), alvo1);
    imprimirResultado("Busca Binária (recursiva):", buscaBinariaRecursiva(arr, alvo1, 0, arr.size() - 1), alvo1);
    imprimirResultado("Busca por Interpolação:", buscaInterpolacao(arr, alvo1), alvo1);
    cout << endl;

    // Teste 2: Buscar elemento inexistente
    int alvo2 = 50;
    cout << "--- Buscando o valor " << alvo2 << " (não existe) ---" << endl;
    imprimirResultado("Busca Linear:", buscaLinear(arr, alvo2), alvo2);
    imprimirResultado("Busca Binária (iterativa):", buscaBinaria(arr, alvo2), alvo2);
    imprimirResultado("Busca Binária (recursiva):", buscaBinariaRecursiva(arr, alvo2, 0, arr.size() - 1), alvo2);
    imprimirResultado("Busca por Interpolação:", buscaInterpolacao(arr, alvo2), alvo2);
    cout << endl;

    // Benchmark com array grande
    cout << "--- Benchmark com 1.000.000 elementos ---" << endl;
    int N = 1000000;
    vector<int> grande(N);
    for (int i = 0; i < N; i++) grande[i] = i * 2; // Array ordenado

    int alvoBench = 999998; // Próximo ao final

    // Busca Linear
    auto inicio = chrono::high_resolution_clock::now();
    buscaLinear(grande, alvoBench);
    auto fim = chrono::high_resolution_clock::now();
    double tempoLinear = chrono::duration<double, milli>(fim - inicio).count();

    // Busca Binária
    inicio = chrono::high_resolution_clock::now();
    buscaBinaria(grande, alvoBench);
    fim = chrono::high_resolution_clock::now();
    double tempoBinaria = chrono::duration<double, milli>(fim - inicio).count();

    // Busca por Interpolação
    inicio = chrono::high_resolution_clock::now();
    buscaInterpolacao(grande, alvoBench);
    fim = chrono::high_resolution_clock::now();
    double tempoInterp = chrono::duration<double, milli>(fim - inicio).count();

    cout << "  " << left << setw(30) << "Busca Linear:"
         << fixed << setprecision(4) << tempoLinear << " ms" << endl;
    cout << "  " << left << setw(30) << "Busca Binária:"
         << fixed << setprecision(4) << tempoBinaria << " ms" << endl;
    cout << "  " << left << setw(30) << "Busca por Interpolação:"
         << fixed << setprecision(4) << tempoInterp << " ms" << endl;

    cout << endl;
    cout << "============================================================" << endl;
    cout << "  A Busca Binária é " << fixed << setprecision(0)
         << tempoLinear / max(tempoBinaria, 0.0001) << "x mais rápida" << endl;
    cout << "  que a Busca Linear para 1 milhão de elementos!" << endl;
    cout << "============================================================" << endl;

    return 0;
}
