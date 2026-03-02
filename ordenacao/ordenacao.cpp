/**
 * ============================================================
 * ALGORITMOS DE ORDENAÇÃO EM C++
 * ============================================================
 * Implementações: Bubble Sort, Selection Sort, Insertion Sort,
 *                 Merge Sort e Quick Sort
 * Autor: Inguerson Gomes
 * Curso: Análise e Desenvolvimento de Sistemas (ADS)
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// ===== BUBBLE SORT =====
// Complexidade: O(n²) | Estável | In-place
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    bool trocou;
    for (int i = 0; i < n - 1; i++) {
        trocou = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                trocou = true;
            }
        }
        // Otimização: se não houve troca, array já está ordenado
        if (!trocou) break;
    }
}

// ===== SELECTION SORT =====
// Complexidade: O(n²) | Não estável | In-place
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
        }
    }
}

// ===== INSERTION SORT =====
// Complexidade: O(n²) | Estável | In-place | Eficiente para arrays pequenos
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int chave = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > chave) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = chave;
    }
}

// ===== MERGE SORT =====
// Complexidade: O(n log n) | Estável | Não in-place
void merge(vector<int>& arr, int esq, int meio, int dir) {
    int n1 = meio - esq + 1;
    int n2 = dir - meio;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[esq + i];
    for (int j = 0; j < n2; j++) R[j] = arr[meio + 1 + j];

    int i = 0, j = 0, k = esq;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
}

void mergeSort(vector<int>& arr, int esq, int dir) {
    if (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        mergeSort(arr, esq, meio);
        mergeSort(arr, meio + 1, dir);
        merge(arr, esq, meio, dir);
    }
}

// ===== QUICK SORT =====
// Complexidade: O(n log n) médio, O(n²) pior caso | Não estável | In-place
int particionar(vector<int>& arr, int baixo, int alto) {
    int pivo = arr[alto];
    int i = baixo - 1;

    for (int j = baixo; j < alto; j++) {
        if (arr[j] < pivo) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[alto]);
    return i + 1;
}

void quickSort(vector<int>& arr, int baixo, int alto) {
    if (baixo < alto) {
        int pi = particionar(arr, baixo, alto);
        quickSort(arr, baixo, pi - 1);
        quickSort(arr, pi + 1, alto);
    }
}

// ===== FUNÇÕES AUXILIARES =====
vector<int> gerarArrayAleatorio(int tamanho, int maxVal = 10000) {
    vector<int> arr(tamanho);
    for (int i = 0; i < tamanho; i++) {
        arr[i] = rand() % maxVal;
    }
    return arr;
}

void imprimirArray(const vector<int>& arr, int limite = 20) {
    int n = min((int)arr.size(), limite);
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    if ((int)arr.size() > limite) cout << ", ...";
    cout << "]" << endl;
}

bool estaOrdenado(const vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) return false;
    }
    return true;
}

// ===== BENCHMARK =====
template<typename Func>
double medirTempo(Func func, vector<int>& arr) {
    auto inicio = chrono::high_resolution_clock::now();
    func(arr);
    auto fim = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duracao = fim - inicio;
    return duracao.count();
}

// ===== MAIN =====
int main() {
    srand(time(0));

    cout << "============================================================" << endl;
    cout << "   ALGORITMOS DE ORDENAÇÃO EM C++" << endl;
    cout << "   Autor: Inguerson Gomes | ADS" << endl;
    cout << "============================================================" << endl;
    cout << endl;

    // Demonstração com array pequeno
    cout << "--- Demonstração com array pequeno ---" << endl;
    vector<int> demo = {64, 34, 25, 12, 22, 11, 90, 45, 78, 33};
    cout << "Array original: ";
    imprimirArray(demo);

    vector<int> copia = demo;
    bubbleSort(copia);
    cout << "Bubble Sort:    ";
    imprimirArray(copia);

    copia = demo;
    selectionSort(copia);
    cout << "Selection Sort: ";
    imprimirArray(copia);

    copia = demo;
    insertionSort(copia);
    cout << "Insertion Sort: ";
    imprimirArray(copia);

    copia = demo;
    mergeSort(copia, 0, copia.size() - 1);
    cout << "Merge Sort:     ";
    imprimirArray(copia);

    copia = demo;
    quickSort(copia, 0, copia.size() - 1);
    cout << "Quick Sort:     ";
    imprimirArray(copia);

    cout << endl;

    // Benchmark com arrays maiores
    cout << "--- Benchmark de Performance ---" << endl;
    cout << endl;

    vector<int> tamanhos = {1000, 5000, 10000};

    cout << left << setw(20) << "Algoritmo"
         << setw(15) << "N=1000"
         << setw(15) << "N=5000"
         << setw(15) << "N=10000" << endl;
    cout << string(65, '-') << endl;

    // Bubble Sort
    cout << left << setw(20) << "Bubble Sort";
    for (int n : tamanhos) {
        vector<int> arr = gerarArrayAleatorio(n);
        double tempo = medirTempo([](vector<int>& a) { bubbleSort(a); }, arr);
        cout << setw(15) << fixed << setprecision(2) << to_string((int)tempo) + " ms";
    }
    cout << endl;

    // Selection Sort
    cout << left << setw(20) << "Selection Sort";
    for (int n : tamanhos) {
        vector<int> arr = gerarArrayAleatorio(n);
        double tempo = medirTempo([](vector<int>& a) { selectionSort(a); }, arr);
        cout << setw(15) << to_string((int)tempo) + " ms";
    }
    cout << endl;

    // Insertion Sort
    cout << left << setw(20) << "Insertion Sort";
    for (int n : tamanhos) {
        vector<int> arr = gerarArrayAleatorio(n);
        double tempo = medirTempo([](vector<int>& a) { insertionSort(a); }, arr);
        cout << setw(15) << to_string((int)tempo) + " ms";
    }
    cout << endl;

    // Merge Sort
    cout << left << setw(20) << "Merge Sort";
    for (int n : tamanhos) {
        vector<int> arr = gerarArrayAleatorio(n);
        double tempo = medirTempo([](vector<int>& a) { mergeSort(a, 0, a.size() - 1); }, arr);
        cout << setw(15) << to_string((int)tempo) + " ms";
    }
    cout << endl;

    // Quick Sort
    cout << left << setw(20) << "Quick Sort";
    for (int n : tamanhos) {
        vector<int> arr = gerarArrayAleatorio(n);
        double tempo = medirTempo([](vector<int>& a) { quickSort(a, 0, a.size() - 1); }, arr);
        cout << setw(15) << to_string((int)tempo) + " ms";
    }
    cout << endl;

    cout << endl;
    cout << "============================================================" << endl;
    cout << "  Conclusão: Merge Sort e Quick Sort são significativamente" << endl;
    cout << "  mais rápidos para grandes volumes de dados (O(n log n))." << endl;
    cout << "============================================================" << endl;

    return 0;
}
