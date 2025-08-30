# Calculadora de Álgebra Linear em C

## Descrição do Projeto

Este projeto é o trabalho final das disciplinas de **Algoritmos e Técnicas de Programação 2** e **Álgebra Linear**. Trata-se de um programa de console, desenvolvido inteiramente na linguagem C, que serve como uma ferramenta robusta para a solução de diversos problemas de Álgebra Linear.

O sistema foi construído do zero, sem o uso de bibliotecas externas de álgebra, com foco na aplicação de conceitos fundamentais de programação, como alocação dinâmica de memória, uso de estruturas (`struct`), modularização de código em uma biblioteca de funções, manipulação de ponteiros e leitura/escrita de arquivos.

## Funcionalidades Implementadas

O programa possui uma interface de menu amigável e implementa todas as funcionalidades solicitadas, sendo capaz de resolver 100% dos problemas propostos na prova final da disciplina.

-   **Resolução de Sistemas Lineares:**
    -   Resolve sistemas de qualquer dimensão `m x n`.
    -   Identifica corretamente se o sistema possui **solução única**, **infinitas soluções** ou **nenhuma solução**.

-   **Análise de Transformações Lineares:**
    -   Verifica se uma transformação linear (representada por uma matriz `m x n`) é **injetora**, **sobrejetora** e/ou **bijetora**.

-   **Determinação de Bases:**
    -   Verifica se um conjunto de vetores fornecido forma uma base para os espaços R² ou R³.

-   **Cálculo de Autovalores e Autovetores:**
    -   **Matrizes 2x2:** Realiza o cálculo completo, incluindo casos com resultados **reais** e **complexos**.
    -   **Matrizes 3x3:** Implementa um algoritmo para encontrar autovalores que são raízes inteiras do polinômio característico.

-   **Diagonalização de Matrizes:**
    -   Verifica se uma matriz 2x2 é diagonalizável sobre os números reais.
    -   Caso seja, exibe a matriz diagonal `D` e a matriz de mudança de base `P`.

-   **Entrada de Dados Avançada:**
    -   O sistema é capaz de ler e interpretar expressões matemáticas simples, como frações (`1/2`) e raízes quadradas (`sqrt(3)/2`), tanto da entrada do usuário quanto de arquivos.

## Tecnologias e Conceitos Aplicados

-   **Linguagem:** C (padrão C99/C11)
-   **Compilador:** GCC (MinGW para Windows)
-   **Conceitos Chave:**
    -   Alocação Dinâmica de Memória (`malloc`, `free`)
    -   Ponteiros e Ponteiros para Ponteiros
    -   Estruturas (`struct`) para Tipos de Dados Abstratos (Matriz, Complexo)
    -   Modularização (criação da biblioteca `linalg.h` e `linalg.c`)
    -   Manipulação de Arquivos (`fopen`, `fscanf`, `fclose`)
    -   Parsing de Strings para a leitura de expressões

## Como Compilar e Executar

1.  **Compilação:**
    Certifique-se de ter o compilador GCC instalado. Abra um terminal na pasta raiz do projeto e execute o seguinte comando:
    ```sh
    gcc main.c linalg.c -o algebra_linear -lm
    ```
    *O `-lm` no final é necessário para vincular a biblioteca `math.h`.*

2.  **Execução:**
    -   No Windows:
        ```sh
        .\algebra_linear.exe
        ```
    -   No Linux ou macOS:
        ```sh
        ./algebra_linear
        ```

## Formato dos Arquivos de Entrada

O programa pode ler matrizes de arquivos `.txt`. O formato deve ser:
-   A primeira linha contém dois inteiros: `numero_de_linhas` e `numero_de_colunas`.
-   As linhas seguintes contêm os elementos da matriz, separados por espaços.

**Exemplo de arquivo:**
```txt
3 3
1.0 2.0 3.0
4.0 5.0 6.0
7.0 8.0 9.0
```

**Exemplo com expressões matemáticas:**
```txt
2 2
1/2 -sqrt(3)/2
sqrt(3)/2 1/2
```

**Exemplo de formato para inserir o arquivo no programa**

C:\ArquivosResolucaoProva\4E5_Func5\4a.txt

## Autor

-   **Nome:** Lucas Gonçalves de Moraes
-   **Instituição:** Instituto Federal de Goiás (IFG) - Campus Inhumas
-   **Curso:** Bacharelado em Engenharia de Software