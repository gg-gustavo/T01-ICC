
# Trabalho 01 - Solução de Sistemas Lineares Esparsos com Pré-condicionadores

* **Aluno:** GUSTAVO GABRIEL RIPKA
* **GRR:** 20203935

Este projeto, desenvolvido para a disciplina de Introdução à Ciência da Computação (ICC), é um programa em C para resolver sistemas lineares esparsos do tipo **Ax=b** utilizando o método dos Gradientes Conjugados. O programa foi projetado para avaliar a eficiência do método com e sem o uso de pré-condicionadores.

## 🎲 Funcionalidades Principais

  - **Método dos Gradientes Conjugados**: Implementação do algoritmo iterativo para encontrar soluções de sistemas lineares.
  - **Matrizes K-Diagonais**: Geração e manipulação de matrizes esparsas, focando apenas nos elementos não-nulos para otimizar o desempenho.
  - **Geração de Sistema Simétrico Positivo Definido**: Converte um sistema linear genérico `Ax=b` em um sistema `(A^T * A)x = A^T * b` para garantir a convergência do método.
  - **Suporte a Pré-condicionadores**:
      - **Sem pré-condicionador** (`ω = -1`): Utiliza a matriz identidade.
      - **Pré-condicionador de Jacobi** (`ω = 0.0`): Utiliza a diagonal da matriz A como pré-condicionador.
  - **Medição de Desempenho**: Cronometragem detalhada do tempo gasto nas etapas de pré-condicionamento, no tempo médio por iteração e no cálculo do resíduo final.
  - **Critérios de Parada Configuráveis**: Permite ao usuário definir o número máximo de iterações e a tolerância do erro.
  - **Saída Formatada**: Os resultados são exibidos em um formato padrão para facilitar a análise e a avaliação automática.

## 🖥️ Uso do Programa

O programa `cgSolver` lê 5 parâmetros da entrada padrão (`stdin`).

**Execute no terminal:**

```bash
./cgSolver
```

Após a execução, o programa aguardará a entrada dos 5 valores, que devem ser fornecidos na mesma linha, separados por espaços.

  - **Formato da Entrada:**
    `n k ω maxit ε`

  - **Parâmetros:**

      - `n`: A dimensão do sistema linear (um inteiro `n > 10`).
      - `k`: O número de diagonais da matriz `A` (um inteiro `k > 1` e ímpar).
      - `ω`: O tipo de pré-condicionador:
          - `ω = -1`: Sem pré-condicionador.
          - `ω = 0.0`: Pré-condicionador de Jacobi.
      - `maxit`: O número máximo de iterações a serem executadas.
      - `ε`: O erro máximo tolerado, usado como critério de parada (`max(|x_i - x_{i-1}|) < ε`).

  - **Exemplo de Execução com `echo`:**

<!-- end list -->

```bash
# Sem pré-condicionador
echo "20 3 -1 100 0.0001" | ./cgSolver

# Com pré-condicionador de Jacobi
echo "20 3 0.0 100 0.0001" | ./cgSolver
```

## 🚀 Como Baixar e Executar

### Pré-requisitos

  - Compilador C (como o **GCC**)
  - Utilitário **Make**

### Instruções

1.  **Clone o repositório:**

    ```bash
    git clone https://github.com/gg-gustavo/T01-ICC
    cd T01-ICC
    ```

2.  **Compile o projeto:**
    O `Makefile` fornecido compila todos os módulos e gera o executável `cgSolver`.

    ```bash
    make
    ```

3.  **Execute o programa:**

    ```bash
    ./cgSolver
    ```

    (Lembre-se de fornecer os 5 parâmetros de entrada após a execução)

4.  **Limpeza dos arquivos:**

      - Para remover os arquivos objeto (`.o`):
        ```bash
        make clean
        ```
      - Para remover todos os arquivos gerados (objetos e o executável):
        ```bash
        make purge
        ```

## 📄 Formato da Saída

O programa imprime os resultados na saída padrão (`stdout`) na seguinte ordem:

1.  **`n`**: A dimensão do sistema.
2.  **`x_1 x_2 ... x_n`**: O vetor solução `x`, com cada elemento impresso com 16 casas de precisão.
3.  **`norma`**: A norma máxima do erro aproximado na última iteração.
4.  **`resíduo`**: A norma Euclidiana do resíduo (`||b - Ax||`).
5.  **`tempo_pc`**: Tempo (em milissegundos) para o pré-processamento e cálculo do pré-condicionador.
6.  **`tempo_iter`**: Tempo médio (em milissegundos) por iteração do método.
7.  **`tempo_residuo`**: Tempo (em milissegundos) para calcular o resíduo final.
