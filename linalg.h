#ifndef LINALG_H
#define LINALG_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// -----------------------------------------------------------------------------
// Estrutura de Dados
// -----------------------------------------------------------------------------

/**
 * @brief Estrutura para representar uma matriz com alocação dinâmica.
 * @details Armazena o ponteiro para os dados da matriz e suas dimensões.
 */
typedef struct {
    int linhas;
    int colunas;
    double** dados; // Ponteiro de ponteiros para os elementos da matriz
} Matriz;

/**
 * @brief Estrutura para representar um número complexo.
 * @details Armazena a parte real e a parte imaginária de um número complexo.
 */
typedef struct {
    double real;
    double imag;
} Complexo;


// -----------------------------------------------------------------------------
// Protótipos das Funções: Operações com Matrizes
// -----------------------------------------------------------------------------

Matriz* criar_matriz(int linhas, int colunas);
void liberar_matriz(Matriz* m);
void imprimir_matriz(const Matriz* m);
Matriz* ler_matriz_do_usuario();
Matriz* ler_matriz_de_arquivo(const char* nome_arquivo);
Matriz* copiar_matriz(const Matriz* origem);

// -----------------------------------------------------------------------------
// Protótipos das Funções: Algoritmos de Álgebra Linear
// -----------------------------------------------------------------------------

bool forma_escalonada(Matriz* m);
bool eliminacao_gaussiana(Matriz* m);
Matriz* resolver_sistema(const Matriz* matriz_aumentada);
int verificar_consistencia_sistema(const Matriz* matriz_escalonada);
int calcular_posto_matriz(const Matriz* m);
void verificar_tipo_transformacao(const Matriz* m);
double calcular_determinante(const Matriz* m);
void calcular_autovalores_autovetores_2x2(const Matriz* m);
void calcular_autovalores_autovetores_3x3(const Matriz* m);

// -----------------------------------------------------------------------------
// Protótipos das Funções: Auxiliares e Aritmética Complexa
// -----------------------------------------------------------------------------

double converter_string_para_double(char* str);
Complexo criar_complexo(double real, double imag);
void imprimir_complexo(Complexo c);
Complexo dividir_complexos(Complexo c1, Complexo c2);

#endif // LINALG_H