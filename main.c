#include "linalg.h"
#include <stdio.h>
#include <stdbool.h>

void exibir_menu() {
    printf("\n--- Menu Principal ---\n");
    printf("1. Criar e testar uma matriz\n");
    printf("2. Resolver Sistema Linear\n");
    printf("3. Verificar Injetividade, Sobrejetividade e Bijetividade\n");
    printf("4. Determinar se um conjunto de vetores forma uma Base\n");
    printf("5. Calcular Autovalores e Autovetores\n");
    printf("6. Sair\n");
    printf("----------------------\n");
    printf("Escolha uma opcao: ");
}

void exibir_submenu() {
    printf("1. Entrada do usuario\n");
    printf("2. Entrada via arquivo\n");
    printf("Escolha uma opcao: ");
}

int main() {

    int opcao;
    Matriz* matriz = NULL;
    Matriz* matriz_aumentada = NULL;
    Matriz* solucao = NULL;
    char nome_arquivo[256];

    do {
        exibir_menu();
        scanf("%d", &opcao);
        while (getchar() != '\n'); 

        switch (opcao) {
            case 1: {
                int sub_opcao = 0;
                exibir_submenu();
                scanf("%d", &sub_opcao);
                while (getchar() != '\n');

                if (sub_opcao == 1) {
                    matriz = ler_matriz_do_usuario();
                } else if (sub_opcao == 2) {
                    printf("Informe o nome do arquivo (ex: 'matriz.txt'): ");
                    scanf("%s", nome_arquivo);
                    matriz = ler_matriz_de_arquivo(nome_arquivo);
                } else {
                    printf("Opcao invalida. Retornando ao menu principal.\n");
                    break;
                }
                
                if (matriz != NULL) {
                    imprimir_matriz(matriz);
                    liberar_matriz(matriz);
                } else {
                    printf("Falha na leitura da matriz.\n");
                }
                break;
            }
            case 2: {
                int sub_opcao = 0;
                exibir_submenu();
                scanf("%d", &sub_opcao);
                while (getchar() != '\n');
                
                if (sub_opcao == 1) {
                    printf("Informe a matriz aumentada (A|b):\n");
                    matriz_aumentada = ler_matriz_do_usuario();
                } else if (sub_opcao == 2) {
                    printf("Informe o nome do arquivo da matriz aumentada: ");
                    scanf("%s", nome_arquivo);
                    matriz_aumentada = ler_matriz_de_arquivo(nome_arquivo);
                } else {
                    printf("Opcao invalida. Retornando ao menu principal.\n");
                    break;
                }

                if (matriz_aumentada == NULL) {
                    printf("Falha na leitura da matriz. Tente novamente.\n");
                    break;
                }
                
                Matriz* matriz_de_trabalho = copiar_matriz(matriz_aumentada);
                if (matriz_de_trabalho == NULL) {
                    printf("Erro: Falha ao copiar a matriz.\n");
                    liberar_matriz(matriz_aumentada);
                    break;
                }

                // Escalonamos a matriz
                forma_escalonada(matriz_de_trabalho);
                printf("\nMatriz escalonada (forma final):\n");
                imprimir_matriz(matriz_de_trabalho);

                // Verificamos a consistência para qualquer tipo de sistema
                int consistencia = verificar_consistencia_sistema(matriz_de_trabalho);

                if (consistencia == 0) { // Solução Única
                    // Para ter solução única, o sistema precisa ser quadrado
                    if (matriz_de_trabalho->linhas == matriz_de_trabalho->colunas - 1) {
                        solucao = resolver_sistema(matriz_de_trabalho);
                        if (solucao != NULL) {
                            printf("\nO sistema tem SOLUCAO UNICA:\n");
                            imprimir_matriz(solucao);
                            liberar_matriz(solucao);
                        } else {
                             printf("Erro: Falha ao calcular a solucao.\n");
                        }
                    } else {
                         // Este caso teoricamente não será alcançado se a consistência for 0 para não-quadrados
                         printf("\nO sistema tem SOLUCAO UNICA, mas a logica para exibi-la nao foi implementada para sistemas nao-quadrados.\n");
                    }
                } else if (consistencia == 1) { // Infinitas Soluções
                    printf("\nO sistema tem INFINITAS SOLUCOES (Sistema Possivel e Indeterminado).\n");
                } else if (consistencia == 2) { // Nenhuma Solução
                    printf("\nO sistema NAO TEM SOLUCAO (Sistema Impossivel).\n");
                }
                
                liberar_matriz(matriz_de_trabalho);
                liberar_matriz(matriz_aumentada);
                break;
            }
            case 3: {
                printf("Informe a matriz para analise de injetividade/sobrejetividade:\n");
                int sub_opcao = 0;
                exibir_submenu();
                scanf("%d", &sub_opcao);
                while (getchar() != '\n');
                
                if (sub_opcao == 1) {
                    matriz = ler_matriz_do_usuario();
                } else if (sub_opcao == 2) {
                    printf("Informe o nome do arquivo da matriz: ");
                    scanf("%s", nome_arquivo);
                    matriz = ler_matriz_de_arquivo(nome_arquivo);
                } else {
                    printf("Opcao invalida. Retornando ao menu principal.\n");
                    break;
                }

                if (matriz != NULL) {
                    imprimir_matriz(matriz);
                    verificar_tipo_transformacao(matriz);
                    liberar_matriz(matriz);
                } else {
                    printf("Falha na leitura da matriz.\n");
                }
                break;
            }
            case 4: {
                int dimensao;
                printf("Informe a dimensao do espaco (2 para R^2, 3 para R^3): ");
                scanf("%d", &dimensao);
                while (getchar() != '\n');

                if (dimensao != 2 && dimensao != 3) {
                    printf("Dimensao invalida. Apenas 2 ou 3 sao suportados.\n");
                    break;
                }
                
                printf("Como deseja fornecer os vetores?\n");
                int sub_opcao = 0;
                exibir_submenu();
                scanf("%d", &sub_opcao);
                while (getchar() != '\n');

                Matriz* matriz_base = NULL;
                
                if (sub_opcao == 1) { // Entrada de vetores pelo usuário
                    printf("Informe o numero de vetores que deseja testar: ");
                    int num_vetores;
                    scanf("%d", &num_vetores);
                    while (getchar() != '\n');

                    // Primeira verificação: o número de vetores deve ser igual à dimensão do espaço.
                    if (num_vetores != dimensao) {
                        printf("\n--- RESULTADO ---\n");
                        printf("NAO forma uma base.\n");
                        printf("Motivo: Para formar uma base para R^%d, sao necessarios exatamente %d vetores.\n", dimensao, dimensao);
                        printf("-----------------\n");
                        break;
                    }

                    // Se o número de vetores estiver correto, criamos a matriz.
                    matriz_base = criar_matriz(dimensao, dimensao);
                    if (matriz_base == NULL) {
                        printf("Erro ao alocar memoria para a matriz.\n");
                        break;
                    }

                    printf("Informe os componentes de cada vetor:\n");
                    for (int i = 0; i < dimensao; i++) { // Loop para cada vetor (coluna)
                        printf("Vetor %d:\n", i + 1);
                        for (int j = 0; j < dimensao; j++) { // Loop para cada componente do vetor (linha)
                            printf("  Componente %d: ", j + 1);
                            char buffer[256];
                            scanf("%s", buffer);
                            matriz_base->dados[j][i] = converter_string_para_double(buffer);
                        }
                    }
                    while (getchar() != '\n');

                } else if (sub_opcao == 2) { // Entrada de vetores via arquivo
                    printf("Informe o nome do arquivo da matriz (vetores nas colunas): ");
                    scanf("%s", nome_arquivo);
                    matriz_base = ler_matriz_de_arquivo(nome_arquivo);

                    if (matriz_base != NULL) {
                        // Verificação de consistência para a entrada de arquivo
                        if (matriz_base->linhas != dimensao || matriz_base->colunas != dimensao) {
                            printf("\nErro: A matriz do arquivo (%dx%d) nao corresponde a %d vetores na dimensao R^%d.\n", 
                                   matriz_base->linhas, matriz_base->colunas, dimensao, dimensao);
                            liberar_matriz(matriz_base);
                            matriz_base = NULL; // Impede o processamento
                        }
                    }
                } else {
                    printf("Opcao invalida. Retornando ao menu principal.\n");
                    break;
                }
                
                // Se a matriz foi criada com sucesso, realiza a análise
                if (matriz_base != NULL) {
                    printf("\nMatriz formada pelos vetores (vetores sao as colunas):\n");
                    imprimir_matriz(matriz_base);

                    int posto = calcular_posto_matriz(matriz_base);
                    printf("\nPosto (Rank) da matriz: %d\n", posto);
                    
                    printf("\n--- RESULTADO ---\n");
                    if (posto == dimensao) {
                        printf("SIM, o conjunto de vetores forma uma base para R^%d.\n", dimensao);
                        printf("Motivo: Sao %d vetores linearmente independentes em um espaco de dimensao %d.\n", dimensao, dimensao);
                    } else {
                        printf("NAO, o conjunto de vetores nao forma uma base para R^%d.\n", dimensao);
                        printf("Motivo: Os vetores sao linearmente dependentes (posto da matriz e %d, esperado %d).\n", posto, dimensao);
                    }
                    printf("-----------------\n");

                    liberar_matriz(matriz_base);
                } else {
                    
                    if(sub_opcao == 2) printf("Falha na leitura da matriz do arquivo.\n");
                }
                break;
            }
            case 5: { 
                printf("Informe a matriz quadrada para calculo de autovalores/autovetores:\n");
                int sub_opcao = 0;
                exibir_submenu();
                scanf("%d", &sub_opcao);
                while (getchar() != '\n');
                
                if (sub_opcao == 1) {
                    matriz = ler_matriz_do_usuario();
                } else if (sub_opcao == 2) {
                    printf("Informe o nome do arquivo da matriz: ");
                    scanf("%s", nome_arquivo);
                    matriz = ler_matriz_de_arquivo(nome_arquivo);
                } else {
                    printf("Opcao invalida. Retornando ao menu principal.\n");
                    break;
                }

                if (matriz != NULL) {
                    if (matriz->linhas != matriz->colunas) {
                        printf("\nErro: A matriz precisa ser quadrada para esta operacao.\n");
                    } else if (matriz->linhas == 2) {
                        calcular_autovalores_autovetores_2x2(matriz);
                    } else if (matriz->linhas == 3) {
                        calcular_autovalores_autovetores_3x3(matriz);
                    } else {
                        printf("\nO calculo de autovalores e autovetores e suportado apenas para matrizes 2x2 e 3x3.\n");
                    }
                    liberar_matriz(matriz);
                } else {
                    printf("Falha na leitura da matriz.\n");
                }
                break;
            }
            case 6: 
                printf("Saindo do programa. Ate mais!\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 6);

    return 0;
}