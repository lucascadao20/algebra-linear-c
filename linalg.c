#include "linalg.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

/**
 * @brief Converte uma string com uma expressão matemática simples para um double.
 * @param str A string de entrada (ex: "5.0", "1/2", "sqrt(3)/2", "-sqrt(3)/2").
 * @return O valor double calculado.
 */
double converter_string_para_double(char* expressao) {
    char* ponteiro_sqrt = strstr(expressao, "sqrt");
    char* ponteiro_div = strstr(expressao, "/");
    double sinal = 1.0;

    if (expressao[0] == '-') {
        sinal = -1.0;
        // Avança o ponteiro para depois do sinal
        expressao++; 
    }

    if (ponteiro_sqrt != NULL) {
        double numero_dentro_da_raiz = 0;
        // Extrai o número de dentro de sqrt
        sscanf(ponteiro_sqrt, "sqrt(%lf)", &numero_dentro_da_raiz);
        double valor_da_raiz = sqrt(numero_dentro_da_raiz);

        if (ponteiro_div != NULL) {
            double denominador = 0;
            // Extrai o número depois da barra '/'
            sscanf(ponteiro_div, "/%lf", &denominador);
            return sinal * valor_da_raiz / denominador;
        } else {
            return sinal * valor_da_raiz;
        }
    } else if (ponteiro_div != NULL) {
        double numerador = 0, denominador = 0;
        sscanf(expressao, "%lf/%lf", &numerador, &denominador);
        if (denominador != 0) {
            return sinal * numerador / denominador;
        } else {
            return 0.0; // Divisão por zero
        }
    }

    // Se não for expressão, converte diretamente para double
    return sinal * atof(expressao);
}

/**
 * @brief Cria um número complexo.
 * @param real A parte real.
 * @param imag A parte imaginária.
 * @return O número complexo criado.
 */
Complexo criar_complexo(double real, double imag) {
    Complexo c;
    c.real = real;
    c.imag = imag;
    return c;
}

/**
 * @brief Imprime um número complexo no formato a + bi.
 * @param c O número complexo.
 */
void imprimir_complexo(Complexo c) {
    if (fabs(c.imag) < 1e-9) {
        printf("%10.4f", c.real);
    } else if (c.imag > 0) {
        printf("%10.4f + %10.4fi", c.real, c.imag);
    } else {
        printf("%10.4f - %10.4fi", c.real, -c.imag);
    }
}

/**
 * @brief Divide dois números complexos.
 * @param c1 Numerador.
 * @param c2 Denominador.
 * @return O resultado da divisão c1 / c2.
 */
Complexo dividir_complexos(Complexo c1, Complexo c2) {
    double denominador = c2.real * c2.real + c2.imag * c2.imag;
    if (fabs(denominador) < 1e-9) return criar_complexo(0,0); // Evita divisão por zero
    double real = (c1.real * c2.real + c1.imag * c2.imag) / denominador;
    double imag = (c1.imag * c2.real - c1.real * c2.imag) / denominador;
    return criar_complexo(real, imag);
}

/**
 * @brief Aloca dinamicamente uma nova matriz.
 * @param linhas O número de linhas da matriz.
 * @param colunas O número de colunas da matriz.
 * @return Um ponteiro para a nova matriz alocada. Retorna NULL em caso de falha.
 */
Matriz* criar_matriz(int linhas, int colunas) {
    if (linhas <= 0 || colunas <= 0) {
        return NULL;
    }
    Matriz* m = (Matriz*)malloc(sizeof(Matriz));
    if (m == NULL) {
        return NULL;
    }
    m->linhas = linhas;
    m->colunas = colunas;
    m->dados = (double**)malloc(linhas * sizeof(double*));
    if (m->dados == NULL) {
        free(m);
        return NULL;
    }
    for (int i = 0; i < linhas; i++) {
        m->dados[i] = (double*)malloc(colunas * sizeof(double));
        if (m->dados[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(m->dados[j]);
            }
            free(m->dados);
            free(m);
            return NULL;
        }
    }
    return m;
}

/**
 * @brief Libera a memória alocada para uma matriz.
 * @param m O ponteiro para a matriz a ser liberada.
 */
void liberar_matriz(Matriz* m) {
    if (m == NULL) return;
    for (int i = 0; i < m->linhas; i++) {
        free(m->dados[i]);
    }
    free(m->dados);
    free(m);
}

/**
 * @brief Imprime uma matriz na saída padrão, formatando os valores com precisão de ponto flutuante.
 * @param m O ponteiro para a matriz a ser impressa.
 */
void imprimir_matriz(const Matriz* m) {
    if (m == NULL) {
        printf("Erro: Matriz nula.\n");
        return;
    }
    printf("Matriz (%d x %d):\n", m->linhas, m->colunas);
    for (int i = 0; i < m->linhas; i++) {
        for (int j = 0; j < m->colunas; j++) {
            printf("%10.4f ", m->dados[i][j]);
        }
        printf("\n");
    }
}

/**
 * @brief Lê uma matriz a partir da entrada do usuário, agora com suporte a expressões.
 * @return Um ponteiro para a matriz lida. Retorna NULL em caso de erro.
 */
Matriz* ler_matriz_do_usuario() {
    int linhas, colunas;
    printf("Informe o numero de linhas da matriz: ");
    scanf("%d", &linhas);
    printf("Informe o numero de colunas da matriz: ");
    scanf("%d", &colunas);
    Matriz* m = criar_matriz(linhas, colunas);
    if (m == NULL) {
        printf("Erro: Falha ao alocar a matriz.\n");
        return NULL;
    }

    printf("Informe os elementos da matriz (ex: 5, 1/2, sqrt(3)/2):\n");
    char buffer_entrada[256];
    for (int i = 0; i < m->linhas; i++) {
        for (int j = 0; j < m->colunas; j++) {
            printf("Elemento[%d][%d]: ", i + 1, j + 1);
            scanf("%s", buffer_entrada);
            m->dados[i][j] = converter_string_para_double(buffer_entrada);
        }
    }
    return m;
}

/**
 * @brief Lê uma matriz a partir de um arquivo, agora com suporte a expressões.
 * @param nome_arquivo O nome do arquivo a ser lido.
 * @return Um ponteiro para a matriz lida. Retorna NULL em caso de erro.
 */
Matriz* ler_matriz_de_arquivo(const char* nome_arquivo) {
    FILE* arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        printf("Erro: Nao foi possivel abrir o arquivo '%s'.\n", nome_arquivo);
        return NULL;
    }
    int linhas, colunas;
    if (fscanf(arquivo, "%d %d", &linhas, &colunas) != 2) {
        printf("Erro: Formato de arquivo invalido.\n");
        fclose(arquivo);
        return NULL;
    }
    Matriz* m = criar_matriz(linhas, colunas);
    if (m == NULL) {
        printf("Erro: Falha ao alocar a matriz para os dados do arquivo.\n");
        fclose(arquivo);
        return NULL;
    }

    char buffer_entrada[256];
    for (int i = 0; i < m->linhas; i++) {
        for (int j = 0; j < m->colunas; j++) {
            if (fscanf(arquivo, "%s", buffer_entrada) != 1) {
                printf("Erro: Falha ao ler elemento do arquivo em [%d][%d].\n", i, j);
                liberar_matriz(m);
                fclose(arquivo);
                return NULL;
            }
            m->dados[i][j] = converter_string_para_double(buffer_entrada);
        }
    }
    fclose(arquivo);
    return m;
}

/**
 * @brief Cria uma cópia exata de uma matriz.
 * @param origem A matriz a ser copiada.
 * @return Um ponteiro para a nova matriz copiada. Retorna NULL em caso de falha.
 */
Matriz* copiar_matriz(const Matriz* origem) {
    if (origem == NULL) {
        return NULL;
    }
    Matriz* destino = criar_matriz(origem->linhas, origem->colunas);
    if (destino == NULL) {
        return NULL;
    }
    for (int i = 0; i < origem->linhas; i++) {
        for (int j = 0; j < origem->colunas; j++) {
            destino->dados[i][j] = origem->dados[i][j];
        }
    }
    return destino;
}

/**
 * @brief Transforma uma matriz para a forma escalonada por linhas.
 * @param m A matriz a ser escalonada (modificável).
 * @return Retorna 'true' se a operação for bem-sucedida.
 */
bool forma_escalonada(Matriz* m) {
    if (m == NULL) {
        return false;
    }
    int linhas = m->linhas;
    int colunas = m->colunas;
    int linha_pivo_atual = 0;

    for (int j = 0; j < colunas && linha_pivo_atual < linhas; j++) {
        int linha_maior_pivo = linha_pivo_atual;
        for (int i = linha_pivo_atual + 1; i < linhas; i++) {
            if (fabs(m->dados[i][j]) > fabs(m->dados[linha_maior_pivo][j])) {
                linha_maior_pivo = i;
            }
        }

        if (linha_maior_pivo != linha_pivo_atual) {
            double* linha_temporaria = m->dados[linha_pivo_atual];
            m->dados[linha_pivo_atual] = m->dados[linha_maior_pivo];
            m->dados[linha_maior_pivo] = linha_temporaria;
        }

        if (fabs(m->dados[linha_pivo_atual][j]) < 1e-9) { 
            continue;
        }
        
        double valor_pivo = m->dados[linha_pivo_atual][j];
        for (int k = j; k < colunas; k++) {
            m->dados[linha_pivo_atual][k] /= valor_pivo;
        }

        for (int i = linha_pivo_atual + 1; i < linhas; i++) {
            double fator = m->dados[i][j];
            for (int k = j; k < colunas; k++) {
                m->dados[i][k] -= fator * m->dados[linha_pivo_atual][k];
            }
        }
        linha_pivo_atual++;
    }
    return true;
}

/**
 * @brief Realiza a eliminação de Gauss em uma matriz aumentada para a resolução do sistema.
 * @param m A matriz aumentada (modificável).
 * @return Retorna 'true' se a eliminação for bem-sucedida, 'false' se a matriz for singular.
 */
bool eliminacao_gaussiana(Matriz* m) {
    if (m == NULL || m->linhas != m->colunas - 1) {
        return forma_escalonada(m); 
    }
    
    forma_escalonada(m);
    
    for (int i = 0; i < m->linhas; i++) {
        if (fabs(m->dados[i][i]) < 1e-9) {
            return false;
        }
    }
    
    return true;
}

/**
 * @brief Resolve um sistema linear usando retro-substituição em uma matriz já escalonada.
 * @param matriz_aumentada A matriz aumentada em forma escalonada.
 * @return Um ponteiro para a matriz (vetor coluna) de soluções. Retorna NULL em caso de erro.
 */
Matriz* resolver_sistema(const Matriz* matriz_aumentada) {
    if (matriz_aumentada == NULL || matriz_aumentada->linhas != matriz_aumentada->colunas - 1) {
        return NULL;
    }
    int num_equacoes = matriz_aumentada->linhas;
    Matriz* solucao = criar_matriz(num_equacoes, 1);
    if (solucao == NULL) {
        return NULL;
    }
    for (int i = num_equacoes - 1; i >= 0; i--) {
        double soma = 0.0;
        for (int j = i + 1; j < num_equacoes; j++) {
            soma += matriz_aumentada->dados[i][j] * solucao->dados[j][0];
        }
        solucao->dados[i][0] = matriz_aumentada->dados[i][num_equacoes] - soma;
    }
    return solucao;
}

/**
 * @brief Verifica a consistência de um sistema linear GERAL (m x n) na forma escalonada.
 * @param matriz_escalonada A matriz aumentada em forma escalonada.
 * @return Retorna 0 para solução única, 1 para infinitas soluções, e 2 para nenhuma solução.
 */
int verificar_consistencia_sistema(const Matriz* matriz_escalonada) {
    if (matriz_escalonada == NULL) return -1;

    int linhas = matriz_escalonada->linhas;
    int colunas = matriz_escalonada->colunas;
    int num_variaveis = colunas - 1;

    for (int i = 0; i < linhas; i++) {
        bool eh_linha_de_zeros = true;
        for (int j = 0; j < num_variaveis; j++) {
            if (fabs(matriz_escalonada->dados[i][j]) > 1e-9) {
                eh_linha_de_zeros = false;
                break;
            }
        }
        if (eh_linha_de_zeros) {
            if (fabs(matriz_escalonada->dados[i][colunas - 1]) > 1e-9) {
                return 2; // Nenhuma solução (Inconsistente)
            }
        }
    }

    int posto = calcular_posto_matriz(matriz_escalonada);
    
    if (posto < num_variaveis) {
        return 1; // Infinitas soluções (Indeterminado)
    }

    return 0; // Solução única (Consistente e Determinado)
}

/**
 * @brief Calcula o posto (rank) de uma matriz.
 * @param m A matriz de entrada (não é modificada).
 * @return O valor do posto da matriz.
 */
int calcular_posto_matriz(const Matriz* m) {
    if (m == NULL) {
        return 0;
    }

    Matriz* matriz_temporaria = copiar_matriz(m);
    if (matriz_temporaria == NULL) {
        return 0;
    }

    forma_escalonada(matriz_temporaria);

    int posto = 0;
    double epsilon = 1e-9;

    for (int i = 0; i < matriz_temporaria->linhas; i++) {
        bool eh_linha_nula = true;
        for (int j = 0; j < matriz_temporaria->colunas; j++) {
            if (fabs(matriz_temporaria->dados[i][j]) > epsilon) {
                eh_linha_nula = false;
                break;
            }
        }
        if (!eh_linha_nula) {
            posto++;
        }
    }

    liberar_matriz(matriz_temporaria);
    return posto;
}

/**
 * @brief Verifica se uma matriz representa uma transformação injetiva, sobrejetiva ou bijetiva.
 * @param m A matriz a ser analisada.
 */
void verificar_tipo_transformacao(const Matriz* m) {
    if (m == NULL) {
        printf("Erro: Matriz nula.\n");
        return;
    }

    int num_linhas = m->linhas;
    int num_colunas = m->colunas;
    int posto = calcular_posto_matriz(m);
    bool eh_injetiva = (posto == num_colunas);
    bool eh_sobrejetiva = (posto == num_linhas);
    bool eh_bijetiva = (eh_injetiva && eh_sobrejetiva);

    printf("\n--- Analise da Transformacao Linear ---\n");
    printf("Matriz de dimensao %d x %d\n", num_linhas, num_colunas);
    printf("Posto (Rank) da Matriz: %d\n\n", posto);
    
    if (num_linhas == num_colunas) {
        printf("A matriz e quadrada (%d x %d).\n", num_linhas, num_colunas);
        if (eh_bijetiva) {
            printf("A transformacao e BIJETIVA.\n");
        } else {
            printf("A transformacao NAO e bijetiva.\n");
        }
    } else {
        printf("A matriz nao e quadrada (%d x %d).\n", num_linhas, num_colunas);
    }

    if (eh_injetiva) {
        printf("A transformacao e INJETIVA.\n");
    } else {
        printf("A transformacao NAO e injetiva.\n");
    }

    if (eh_sobrejetiva) {
        printf("A transformacao e SOBREJETIVA.\n");
    } else {
        printf("A transformacao NAO e sobrejetiva.\n");
    }
    printf("---------------------------------------\n");
}

/**
 * @brief Calcula o determinante de uma matriz 2x2 ou 3x3.
 * @param m A matriz.
 * @return O valor do determinante.
 */
double calcular_determinante(const Matriz* m) {
    if (m == NULL) return 0.0;
    
    if (m->linhas == 2 && m->colunas == 2) {
        return m->dados[0][0] * m->dados[1][1] - m->dados[0][1] * m->dados[1][0];
    }
    
    if (m->linhas == 3 && m->colunas == 3) {
        double det = m->dados[0][0] * m->dados[1][1] * m->dados[2][2] +
                     m->dados[0][1] * m->dados[1][2] * m->dados[2][0] +
                     m->dados[0][2] * m->dados[1][0] * m->dados[2][1] -
                     m->dados[0][2] * m->dados[1][1] * m->dados[2][0] -
                     m->dados[0][0] * m->dados[1][2] * m->dados[2][1] -
                     m->dados[0][1] * m->dados[1][0] * m->dados[2][2];
        return det;
    }
    
    return 0.0;
}

/**
 * @brief Calcula os autovalores, autovetores e tenta diagonalizar uma matriz 2x2.
 * @param m A matriz 2x2.
 */
void calcular_autovalores_autovetores_2x2(const Matriz* m) {
    if (m == NULL || m->linhas != 2 || m->colunas != 2) {
        printf("Erro: Esta funcionalidade e suportada apenas para matrizes 2x2.\n");
        return;
    }
    
    double traco = m->dados[0][0] + m->dados[1][1];
    double det = calcular_determinante(m);
    
    double discriminante = traco * traco - 4 * det;
    
    printf("\n--- Autovalores ---\n");
    if (discriminante >= 0) {
        double lambda1 = (traco + sqrt(discriminante)) / 2.0;
        double lambda2 = (traco - sqrt(discriminante)) / 2.0;
        printf("Autovalor 1 (λ1): %10.4f\n", lambda1);
        printf("Autovalor 2 (λ2): %10.4f\n", lambda2);
        
        printf("\n--- Autovetores ---\n");
        
        Matriz* matriz_temp1 = criar_matriz(2, 2);
        matriz_temp1->dados[0][0] = m->dados[0][0] - lambda1;
        matriz_temp1->dados[0][1] = m->dados[0][1];
        matriz_temp1->dados[1][0] = m->dados[1][0];
        matriz_temp1->dados[1][1] = m->dados[1][1] - lambda1;
        
        double autovetor1_x, autovetor1_y;
        if (fabs(matriz_temp1->dados[0][0]) < 1e-9 && fabs(matriz_temp1->dados[0][1]) < 1e-9) {
            autovetor1_x = -matriz_temp1->dados[1][1];
            autovetor1_y = matriz_temp1->dados[1][0];
        } else {
            autovetor1_x = -matriz_temp1->dados[0][1];
            autovetor1_y = matriz_temp1->dados[0][0];
        }
        if (fabs(autovetor1_x) < 1e-9 && fabs(autovetor1_y) < 1e-9) {
             printf("Autovetor para λ1 = %10.4f: Nao foi possivel calcular um autovetor valido.\n", lambda1);
        } else {
             printf("Autovetor para λ1 = %10.4f:\n[%10.4f]\n[%10.4f]\n", lambda1, autovetor1_x, autovetor1_y);
        }
        liberar_matriz(matriz_temp1);

        double autovetor2_x = 0.0, autovetor2_y = 0.0;
        if (fabs(lambda1 - lambda2) > 1e-9) {
            Matriz* matriz_temp2 = criar_matriz(2, 2);
            matriz_temp2->dados[0][0] = m->dados[0][0] - lambda2;
            matriz_temp2->dados[0][1] = m->dados[0][1];
            matriz_temp2->dados[1][0] = m->dados[1][0];
            matriz_temp2->dados[1][1] = m->dados[1][1] - lambda2;
            
            if (fabs(matriz_temp2->dados[0][0]) < 1e-9 && fabs(matriz_temp2->dados[0][1]) < 1e-9) {
                autovetor2_x = -matriz_temp2->dados[1][1];
                autovetor2_y = matriz_temp2->dados[1][0];
            } else {
                autovetor2_x = -matriz_temp2->dados[0][1];
                autovetor2_y = matriz_temp2->dados[0][0];
            }
             if (fabs(autovetor2_x) < 1e-9 && fabs(autovetor2_y) < 1e-9) {
                printf("Autovetor para λ2 = %10.4f: Nao foi possivel calcular um autovetor valido.\n", lambda2);
            } else {
                printf("Autovetor para λ2 = %10.4f:\n[%10.4f]\n[%10.4f]\n", lambda2, autovetor2_x, autovetor2_y);
            }
            liberar_matriz(matriz_temp2);
        } else {
            printf("Autovetor para λ2 = %10.4f: Autovalor com multiplicidade 2.\n", lambda2);
            autovetor2_x = autovetor1_x;
            autovetor2_y = autovetor1_y;
        }

        printf("\n--- Diagonalizacao ---\n");
        if (fabs(lambda1 - lambda2) > 1e-9) {
            printf("A matriz e diagonalizavel.\n");
            
            Matriz* P = criar_matriz(2, 2);
            P->dados[0][0] = autovetor1_x;
            P->dados[1][0] = autovetor1_y;
            P->dados[0][1] = autovetor2_x;
            P->dados[1][1] = autovetor2_y;
            
            Matriz* D = criar_matriz(2, 2);
            D->dados[0][0] = lambda1;
            D->dados[1][1] = lambda2;
            
            printf("Matriz Diagonal (D):\n");
            imprimir_matriz(D);
            printf("Matriz de Mudanca de Base (P):\n");
            imprimir_matriz(P);

            liberar_matriz(P);
            liberar_matriz(D);
        } else {
            bool eh_escalar = (fabs(m->dados[0][1]) < 1e-9 && fabs(m->dados[1][0]) < 1e-9 && fabs(m->dados[0][0] - m->dados[1][1]) < 1e-9);
            if (eh_escalar) {
                 printf("A matriz e diagonalizavel (ja e diagonal).\n");
            } else {
                printf("A matriz nao e diagonalizavel, pois nao possui 2 autovetores linearmente independentes.\n");
            }
        }
    } else {
        double parte_real = traco / 2.0;
        double parte_imaginaria = sqrt(-discriminante) / 2.0;

        Complexo lambda1 = criar_complexo(parte_real, parte_imaginaria);
        Complexo lambda2 = criar_complexo(parte_real, -parte_imaginaria);

        printf("A matriz tem autovalores complexos conjugados.\n");
        printf("Autovalor 1 (λ1): ");
        imprimir_complexo(lambda1);
        printf("\n");
        printf("Autovalor 2 (λ2): ");
        imprimir_complexo(lambda2);
        printf("\n");
        
        printf("\n--- Autovetores ---\n");
        
        Complexo a11_menos_lambda1 = criar_complexo(m->dados[0][0] - lambda1.real, -lambda1.imag);
        
        if (fabs(a11_menos_lambda1.real) < 1e-9 && fabs(a11_menos_lambda1.imag) < 1e-9) {
             Complexo a22_menos_lambda1 = criar_complexo(m->dados[1][1] - lambda1.real, -lambda1.imag);
             Complexo a21 = criar_complexo(m->dados[1][0], 0);
             Complexo v1 = dividir_complexos(criar_complexo(-(m->dados[1][1]-lambda1.real), -(-lambda1.imag)), a21);
             Complexo v2 = criar_complexo(1, 0);

             printf("Autovetor para λ1:\n[");
             imprimir_complexo(v1);
             printf("]\n[");
             imprimir_complexo(v2);
             printf("]\n");

             printf("Autovetor para λ2 (conjugado):\n[");
             imprimir_complexo(criar_complexo(v1.real, -v1.imag));
             printf("]\n[");
             imprimir_complexo(criar_complexo(v2.real, -v2.imag));
             printf("]\n");
        } else {
            Complexo v1 = dividir_complexos(criar_complexo(-m->dados[0][1], 0), a11_menos_lambda1);
            Complexo v2 = criar_complexo(1, 0);

            printf("Autovetor para λ1:\n[");
            imprimir_complexo(v1);
            printf("]\n[");
            imprimir_complexo(v2);
            printf("]\n");

            printf("Autovetor para λ2 (conjugado):\n[");
            imprimir_complexo(criar_complexo(v1.real, -v1.imag));
            printf("]\n[");
            imprimir_complexo(criar_complexo(v2.real, -v2.imag));
            printf("]\n");
        }
        
        printf("\n--- Diagonalizacao ---\n");
        printf("A matriz nao e diagonalizavel sobre os numeros reais.\n");
    }
}

/**
 * @brief Tenta resolver um polinômio cúbico da forma x³+ax²+bx+c=0.
 * @param a Coeficiente de x².
 * @param b Coeficiente de x.
 * @param c Coeficiente constante.
 * @param raizes Array para armazenar as raízes encontradas.
 * @return Retorna o número de raízes reais encontradas.
 */
int resolver_polinomio_cubico(double a, double b, double c, double raizes[3]) {
    double raiz1 = NAN;
    int c_int = (int)round(c);

    if (fabs(c - c_int) < 1e-9) {
        if (c_int == 0) {
            raiz1 = 0;
        } else {
            for (int i = 1; i <= abs(c_int); i++) {
                if (c_int % i == 0) {
                    double d = (double)i;
                    if (fabs(pow(d, 3) + a * pow(d, 2) + b * d + c) < 1e-9) {
                        raiz1 = d;
                        break;
                    }
                    d = -(double)i;
                    if (fabs(pow(d, 3) + a * pow(d, 2) + b * d + c) < 1e-9) {
                        raiz1 = d;
                        break;
                    }
                }
            }
        }
    }
    
    if (isnan(raiz1)) {
        return 0;
    }

    raizes[0] = raiz1;
    
    double novo_a = a + raiz1;
    double novo_b = b + raiz1 * novo_a;
    
    double discriminante = novo_a * novo_a - 4 * novo_b;
    
    if (discriminante >= 0) {
        raizes[1] = (-novo_a + sqrt(discriminante)) / 2.0;
        raizes[2] = (-novo_a - sqrt(discriminante)) / 2.0;
        return 3;
    } else {
        return 1;
    }
}

/**
 * @brief Calcula os autovalores e autovetores de uma matriz 3x3.
 * @param m A matriz 3x3.
 */
void calcular_autovalores_autovetores_3x3(const Matriz* m) {
    if (m == NULL || m->linhas != 3 || m->colunas != 3) {
        printf("Erro: Esta função é apenas para matrizes 3x3.\n");
        return;
    }

    double traco = m->dados[0][0] + m->dados[1][1] + m->dados[2][2];
    double det = calcular_determinante(m);
    
    double c2 = (m->dados[0][0]*m->dados[1][1] - m->dados[0][1]*m->dados[1][0]) +
                (m->dados[0][0]*m->dados[2][2] - m->dados[0][2]*m->dados[2][0]) +
                (m->dados[1][1]*m->dados[2][2] - m->dados[1][2]*m->dados[2][1]);

    double raizes[3];
    int num_raizes = resolver_polinomio_cubico(-traco, c2, -det, raizes);

    printf("\n--- Autovalores ---\n");
    if (num_raizes == 0) {
        printf("Não foi possível encontrar autovalores inteiros para esta matriz com o método implementado.\n");
        return;
    } else if (num_raizes == 1) {
        printf("A matriz possui um autovalor real e dois complexos (não calculados).\n");
        printf("Autovalor 1 (λ1): %10.4f\n", raizes[0]);
    } else {
        printf("Autovalor 1 (λ1): %10.4f\n", raizes[0]);
        printf("Autovalor 2 (λ2): %10.4f\n", raizes[1]);
        printf("Autovalor 3 (λ3): %10.4f\n", raizes[2]);
    }

    printf("\n--- Autovetores ---\n");
    for (int i = 0; i < num_raizes; i++) {
        double lambda = raizes[i];
        printf("Autovetor para λ%d = %10.4f:\n", i + 1, lambda);

        Matriz* temp = criar_matriz(3, 4);
        for(int r=0; r<3; r++) {
            for(int c=0; c<3; c++) {
                temp->dados[r][c] = m->dados[r][c];
            }
            temp->dados[r][r] -= lambda;
            temp->dados[r][3] = 0;
        }

        forma_escalonada(temp);
        
        double x, y, z;
        z = 1;
        if (fabs(temp->dados[1][1]) > 1e-9) {
            y = - (temp->dados[1][2] * z) / temp->dados[1][1];
        } else {
            y = 1;
        }
        if (fabs(temp->dados[0][0]) > 1e-9) {
            x = - (temp->dados[0][1] * y + temp->dados[0][2] * z) / temp->dados[0][0];
        } else {
            x = 1;
        }
        
        printf("[%10.4f]\n[%10.4f]\n[%10.4f]\n", x, y, z);

        liberar_matriz(temp);
    }
    printf("\n--- Diagonalizacao ---\n");
    printf("A funcionalidade de diagonalizacao para matrizes 3x3 nao esta implementada.\n");
}