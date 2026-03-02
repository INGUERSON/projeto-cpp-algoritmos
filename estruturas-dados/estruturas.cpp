/**
 * ============================================================
 * ESTRUTURAS DE DADOS EM C++
 * ============================================================
 * Implementações: Pilha (Stack), Fila (Queue),
 *                 Lista Encadeada (Linked List)
 * Autor: Inguerson Gomes
 * Curso: Análise e Desenvolvimento de Sistemas (ADS)
 * ============================================================
 */

#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// ============================================================
// PILHA (STACK) — LIFO (Last In, First Out)
// ============================================================
template <typename T>
class Pilha {
private:
    struct No {
        T dado;
        No* proximo;
        No(T val) : dado(val), proximo(nullptr) {}
    };

    No* topo_;
    int tamanho_;

public:
    Pilha() : topo_(nullptr), tamanho_(0) {}

    ~Pilha() {
        while (!vazia()) desempilhar();
    }

    void empilhar(T valor) {
        No* novoNo = new No(valor);
        novoNo->proximo = topo_;
        topo_ = novoNo;
        tamanho_++;
    }

    T desempilhar() {
        if (vazia()) throw runtime_error("Pilha vazia!");
        No* temp = topo_;
        T valor = temp->dado;
        topo_ = topo_->proximo;
        delete temp;
        tamanho_--;
        return valor;
    }

    T topo() const {
        if (vazia()) throw runtime_error("Pilha vazia!");
        return topo_->dado;
    }

    bool vazia() const { return topo_ == nullptr; }
    int tamanho() const { return tamanho_; }

    void imprimir() const {
        cout << "Pilha (topo -> base): [";
        No* atual = topo_;
        while (atual) {
            cout << atual->dado;
            if (atual->proximo) cout << " -> ";
            atual = atual->proximo;
        }
        cout << "]" << endl;
    }
};

// ============================================================
// FILA (QUEUE) — FIFO (First In, First Out)
// ============================================================
template <typename T>
class Fila {
private:
    struct No {
        T dado;
        No* proximo;
        No(T val) : dado(val), proximo(nullptr) {}
    };

    No* frente_;
    No* tras_;
    int tamanho_;

public:
    Fila() : frente_(nullptr), tras_(nullptr), tamanho_(0) {}

    ~Fila() {
        while (!vazia()) desenfileirar();
    }

    void enfileirar(T valor) {
        No* novoNo = new No(valor);
        if (vazia()) {
            frente_ = tras_ = novoNo;
        } else {
            tras_->proximo = novoNo;
            tras_ = novoNo;
        }
        tamanho_++;
    }

    T desenfileirar() {
        if (vazia()) throw runtime_error("Fila vazia!");
        No* temp = frente_;
        T valor = temp->dado;
        frente_ = frente_->proximo;
        if (!frente_) tras_ = nullptr;
        delete temp;
        tamanho_--;
        return valor;
    }

    T frente() const {
        if (vazia()) throw runtime_error("Fila vazia!");
        return frente_->dado;
    }

    bool vazia() const { return frente_ == nullptr; }
    int tamanho() const { return tamanho_; }

    void imprimir() const {
        cout << "Fila (frente -> trás): [";
        No* atual = frente_;
        while (atual) {
            cout << atual->dado;
            if (atual->proximo) cout << " -> ";
            atual = atual->proximo;
        }
        cout << "]" << endl;
    }
};

// ============================================================
// LISTA ENCADEADA (LINKED LIST)
// ============================================================
template <typename T>
class ListaEncadeada {
private:
    struct No {
        T dado;
        No* proximo;
        No(T val) : dado(val), proximo(nullptr) {}
    };

    No* cabeca_;
    int tamanho_;

public:
    ListaEncadeada() : cabeca_(nullptr), tamanho_(0) {}

    ~ListaEncadeada() {
        while (cabeca_) {
            No* temp = cabeca_;
            cabeca_ = cabeca_->proximo;
            delete temp;
        }
    }

    // Inserir no início — O(1)
    void inserirInicio(T valor) {
        No* novoNo = new No(valor);
        novoNo->proximo = cabeca_;
        cabeca_ = novoNo;
        tamanho_++;
    }

    // Inserir no final — O(n)
    void inserirFinal(T valor) {
        No* novoNo = new No(valor);
        if (!cabeca_) {
            cabeca_ = novoNo;
        } else {
            No* atual = cabeca_;
            while (atual->proximo) atual = atual->proximo;
            atual->proximo = novoNo;
        }
        tamanho_++;
    }

    // Inserir em posição específica — O(n)
    void inserirPosicao(T valor, int posicao) {
        if (posicao < 0 || posicao > tamanho_)
            throw runtime_error("Posição inválida!");

        if (posicao == 0) { inserirInicio(valor); return; }

        No* novoNo = new No(valor);
        No* atual = cabeca_;
        for (int i = 0; i < posicao - 1; i++) atual = atual->proximo;
        novoNo->proximo = atual->proximo;
        atual->proximo = novoNo;
        tamanho_++;
    }

    // Remover por valor — O(n)
    bool remover(T valor) {
        if (!cabeca_) return false;

        if (cabeca_->dado == valor) {
            No* temp = cabeca_;
            cabeca_ = cabeca_->proximo;
            delete temp;
            tamanho_--;
            return true;
        }

        No* atual = cabeca_;
        while (atual->proximo && atual->proximo->dado != valor) {
            atual = atual->proximo;
        }

        if (atual->proximo) {
            No* temp = atual->proximo;
            atual->proximo = temp->proximo;
            delete temp;
            tamanho_--;
            return true;
        }

        return false;
    }

    // Buscar — O(n)
    bool buscar(T valor) const {
        No* atual = cabeca_;
        while (atual) {
            if (atual->dado == valor) return true;
            atual = atual->proximo;
        }
        return false;
    }

    // Inverter — O(n)
    void inverter() {
        No* anterior = nullptr;
        No* atual = cabeca_;
        No* proximo = nullptr;

        while (atual) {
            proximo = atual->proximo;
            atual->proximo = anterior;
            anterior = atual;
            atual = proximo;
        }
        cabeca_ = anterior;
    }

    int tamanho() const { return tamanho_; }
    bool vazia() const { return cabeca_ == nullptr; }

    void imprimir() const {
        cout << "Lista: [";
        No* atual = cabeca_;
        while (atual) {
            cout << atual->dado;
            if (atual->proximo) cout << " -> ";
            atual = atual->proximo;
        }
        cout << "]  (tamanho: " << tamanho_ << ")" << endl;
    }
};

// ============================================================
// MAIN — DEMONSTRAÇÕES
// ============================================================
int main() {
    cout << "============================================================" << endl;
    cout << "   ESTRUTURAS DE DADOS EM C++" << endl;
    cout << "   Autor: Inguerson Gomes | ADS" << endl;
    cout << "============================================================" << endl;
    cout << endl;

    // ===== PILHA =====
    cout << "========== PILHA (Stack - LIFO) ==========" << endl;
    Pilha<int> pilha;

    cout << "Empilhando: 10, 20, 30, 40, 50" << endl;
    pilha.empilhar(10);
    pilha.empilhar(20);
    pilha.empilhar(30);
    pilha.empilhar(40);
    pilha.empilhar(50);
    pilha.imprimir();

    cout << "Topo: " << pilha.topo() << endl;
    cout << "Desempilhando: " << pilha.desempilhar() << endl;
    cout << "Desempilhando: " << pilha.desempilhar() << endl;
    pilha.imprimir();
    cout << "Tamanho: " << pilha.tamanho() << endl;
    cout << endl;

    // Exemplo prático: verificar parênteses balanceados
    cout << "-- Exemplo: Verificar parênteses --" << endl;
    string expr = "((a + b) * (c - d))";
    Pilha<char> verificador;
    bool balanceado = true;
    for (char c : expr) {
        if (c == '(') verificador.empilhar(c);
        else if (c == ')') {
            if (verificador.vazia()) { balanceado = false; break; }
            verificador.desempilhar();
        }
    }
    balanceado = balanceado && verificador.vazia();
    cout << "Expressão: \"" << expr << "\"" << endl;
    cout << "Balanceada: " << (balanceado ? "SIM" : "NÃO") << endl;
    cout << endl;

    // ===== FILA =====
    cout << "========== FILA (Queue - FIFO) ==========" << endl;
    Fila<string> fila;

    cout << "Enfileirando: Ana, Bruno, Carla, Diego" << endl;
    fila.enfileirar("Ana");
    fila.enfileirar("Bruno");
    fila.enfileirar("Carla");
    fila.enfileirar("Diego");
    fila.imprimir();

    cout << "Frente: " << fila.frente() << endl;
    cout << "Desenfileirando: " << fila.desenfileirar() << endl;
    cout << "Desenfileirando: " << fila.desenfileirar() << endl;
    fila.imprimir();
    cout << "Tamanho: " << fila.tamanho() << endl;
    cout << endl;

    // ===== LISTA ENCADEADA =====
    cout << "========== LISTA ENCADEADA ==========" << endl;
    ListaEncadeada<int> lista;

    cout << "Inserindo no final: 10, 20, 30" << endl;
    lista.inserirFinal(10);
    lista.inserirFinal(20);
    lista.inserirFinal(30);
    lista.imprimir();

    cout << "Inserindo no início: 5" << endl;
    lista.inserirInicio(5);
    lista.imprimir();

    cout << "Inserindo na posição 2: 15" << endl;
    lista.inserirPosicao(15, 2);
    lista.imprimir();

    cout << "Buscar 20: " << (lista.buscar(20) ? "Encontrado" : "Não encontrado") << endl;
    cout << "Buscar 99: " << (lista.buscar(99) ? "Encontrado" : "Não encontrado") << endl;

    cout << "Removendo 15: " << (lista.remover(15) ? "OK" : "Falha") << endl;
    lista.imprimir();

    cout << "Invertendo a lista..." << endl;
    lista.inverter();
    lista.imprimir();

    cout << endl;
    cout << "============================================================" << endl;
    cout << "  Todas as estruturas implementadas com templates (genéricos)" << endl;
    cout << "  e gerenciamento manual de memória (new/delete)." << endl;
    cout << "============================================================" << endl;

    return 0;
}
