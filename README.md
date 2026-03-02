# Algoritmos e Estruturas de Dados em C++

Implementações completas e comentadas de **algoritmos clássicos** e **estruturas de dados fundamentais** em C++. Este repositório serve como material de estudo e referência para disciplinas de ADS e preparação para entrevistas técnicas.

## Conteúdo

### Algoritmos de Ordenação

| Algoritmo | Complexidade (Média) | Complexidade (Pior) | Estável | In-place |
|-----------|---------------------|---------------------|---------|----------|
| Bubble Sort | O(n²) | O(n²) | Sim | Sim |
| Selection Sort | O(n²) | O(n²) | Não | Sim |
| Insertion Sort | O(n²) | O(n²) | Sim | Sim |
| Merge Sort | O(n log n) | O(n log n) | Sim | Não |
| Quick Sort | O(n log n) | O(n²) | Não | Sim |

O arquivo inclui um benchmark automático que compara a performance de cada algoritmo com arrays de 1.000, 5.000 e 10.000 elementos, demonstrando na prática a diferença entre complexidade quadrática e logarítmica.

### Algoritmos de Busca

| Algoritmo | Complexidade | Requer Ordenação |
|-----------|-------------|-----------------|
| Busca Linear | O(n) | Não |
| Busca Binária (iterativa) | O(log n) | Sim |
| Busca Binária (recursiva) | O(log n) | Sim |
| Busca por Interpolação | O(log log n) | Sim |

O benchmark compara os algoritmos em um array de 1.000.000 de elementos, evidenciando a superioridade da busca binária sobre a busca linear.

### Estruturas de Dados

| Estrutura | Operações Principais |
|-----------|---------------------|
| Pilha (Stack) | empilhar, desempilhar, topo — LIFO |
| Fila (Queue) | enfileirar, desenfileirar, frente — FIFO |
| Lista Encadeada | inserir, remover, buscar, inverter |

Todas as estruturas foram implementadas com templates (genéricos) e gerenciamento manual de memória, demonstrando domínio de ponteiros e alocação dinâmica em C++.

## Como Compilar e Executar

```bash
# Ordenação
g++ -o ordenacao ordenacao/ordenacao.cpp -std=c++17
./ordenacao

# Busca
g++ -o busca busca/busca.cpp -std=c++17
./busca

# Estruturas de Dados
g++ -o estruturas estruturas-dados/estruturas.cpp -std=c++17
./estruturas
```

## Autor

**Inguerson Gomes** — Desenvolvedor Fullstack | ADS
