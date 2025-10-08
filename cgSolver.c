// Arquivo: cgSolver.c (CONTEÚDO CORRETO)

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "utils.h"
#include "sislin.h"

// Funções auxiliares adaptadas para a representação de matriz 1D
void mult_mat_vetor(real_t *A, real_t *v, int n, real_t *res) {
    for (int i = 0; i < n; ++i) {
        res[i] = 0.0;
        for (int j = 0; j < n; ++j) {
            res[i] += A[i * n + j] * v[j];
        }
    }
}

real_t prod_escalar(real_t *a, real_t *b, int n) {
    real_t sum = 0.0;
    for (int i = 0; i < n; ++i) sum += a[i] * b[i];
    return sum;
}

void solve_precond(real_t *M_diag, real_t *r, real_t *z, int n, real_t w) {
    if (w == -1.0) {
        for (int i = 0; i < n; ++i) z[i] = r[i];
    } else if (w == 0.0) {
        for (int i = 0; i < n; ++i) {
            if (fabs(M_diag[i]) < 1e-10) z[i] = r[i];
            else z[i] = r[i] / M_diag[i];
        }
    }
}

int main() {
    int n, k, maxit;
    real_t w, epsilon;

    if (scanf("%d %d %lf %d %lf", &n, &k, &w, &maxit, &epsilon) != 5) {
        fprintf(stderr, "Erro ao ler os parâmetros de entrada.\n");
        return 1;
    }
    srandom(20252);

    rtime_t tempo_pc = 0.0, tempo_iter = 0.0, tempo_residuo = 0.0;

    // ETAPA 1: Alocar A como **A para criaKDiagonal
    real_t **A = (real_t **) malloc(n * sizeof(real_t *));
    for(int i = 0; i < n; ++i) A[i] = (real_t *) malloc(n * sizeof(real_t));
    real_t *b = NULL;
    
    criaKDiagonal(n, k, A, &b);

    // ETAPA 2: "Achatar" a matriz A para o formato *A para as outras funções
    real_t *A_flat = (real_t *) malloc(n * n * sizeof(real_t));
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            A_flat[i * n + j] = A[i][j];
        }
    }

    // Agora podemos liberar a matriz A original
    for(int i = 0; i < n; ++i) free(A[i]);
    free(A);

    // ETAPA 3: Chamar as outras funções com A_flat
    real_t *A_spd = NULL, *b_spd = NULL;
    genSimetricaPositiva(A_flat, b, n, k, &A_spd, &b_spd, &tempo_pc);
    
    free(A_flat); // A_flat já foi usado e não é mais necessário
    free(b);
    
    // O resto do código continua como antes...
    rtime_t inicio_pc = timestamp();
    real_t *M_diag = NULL;
    if (w == 0.0) {
        rtime_t tempo_dlu;
        geraDLU(A_spd, n, k, &M_diag, NULL, NULL, &tempo_dlu);
        tempo_pc += tempo_dlu;
    }
    tempo_pc += timestamp() - inicio_pc;

    real_t *x = (real_t *) calloc(n, sizeof(real_t));
    real_t *r = (real_t *) calloc(n, sizeof(real_t));
    real_t *p = (real_t *) calloc(n, sizeof(real_t));
    real_t *z = (real_t *) calloc(n, sizeof(real_t));
    real_t *Ap = (real_t *) calloc(n, sizeof(real_t));
    
    for (int i = 0; i < n; ++i) r[i] = b_spd[i];

    solve_precond(M_diag, r, z, n, w);
    for (int i = 0; i < n; ++i) p[i] = z[i];

    real_t rs_old = prod_escalar(r, z, n);
    real_t norma_erro = epsilon + 1.0;
    int iter;

    rtime_t inicio_iter = timestamp();
    for (iter = 0; iter < maxit && norma_erro > epsilon; ++iter) {
        mult_mat_vetor(A_spd, p, n, Ap);
        
        real_t p_Ap = prod_escalar(p, Ap, n);
        if (fabs(p_Ap) < 1e-10) {
            fprintf(stderr, "Erro: Divisão por zero iminente (p_Ap). Método não converge.\n");
            break;
        }
        real_t alpha = rs_old / p_Ap;
        
        norma_erro = 0.0;
        for (int i = 0; i < n; ++i) {
            real_t x_old_i = x[i];
            x[i] += alpha * p[i];
            r[i] -= alpha * Ap[i];
            
            real_t erro_atual = fabs(x[i] - x_old_i);
            if (erro_atual > norma_erro) norma_erro = erro_atual;
        }
        
        solve_precond(M_diag, r, z, n, w);
        real_t rs_new = prod_escalar(r, z, n);
        
        if (fabs(rs_old) < 1e-10) {
            fprintf(stderr, "Erro: Resíduo se tornou zero. Solução pode ser instável.\n");
            break;
        }
        real_t beta = rs_new / rs_old;
        for (int i = 0; i < n; ++i) p[i] = z[i] + beta * p[i];
        rs_old = rs_new;
    }
    rtime_t fim_iter = timestamp();
    tempo_iter = (fim_iter - inicio_iter) / (iter > 0 ? iter : 1);

    real_t residuo = calcResiduoSL(A_spd, b_spd, x, n, k, &tempo_residuo);

    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%.16g ", x[i]);
    printf("\n");
    printf("%.8g\n", norma_erro);
    printf("%.8g\n", residuo);
    printf("%.8g\n", tempo_pc);
    printf("%.8g\n", tempo_iter);
    printf("%.8g\n", tempo_residuo);

    free(A_spd);
    free(b_spd);
    if (M_diag) free(M_diag);
    free(x); free(r); free(p); free(z); free(Ap);

    return 0;
}