// Arquivo: sislin.c (CONTEÚDO CORRETO)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "utils.h"
#include "sislin.h"

static inline real_t generateRandomA( unsigned int i, unsigned int j, unsigned int k );
static inline real_t generateRandomB( unsigned int k );

static inline real_t generateRandomA( unsigned int i, unsigned int j, unsigned int k )
{
  static real_t invRandMax = 1.0 / (real_t)RAND_MAX;
  return ( (i==j) ? (real_t)(k<<1) : 1.0 )  * (real_t)random() * invRandMax;
}

static inline real_t generateRandomB( unsigned int k )
{
  static real_t invRandMax = 1.0 / (real_t)RAND_MAX;
  return (real_t)(k<<2) * (real_t)random() * invRandMax;
}

// Esta função aceita real_t **A e usa A[i][j]
void criaKDiagonal(int n, int k, real_t **A, real_t **B)
{
    int offset = k / 2;
    *B = (real_t *) calloc(n, sizeof(real_t));
    
    for (int i = 0; i < n; ++i) {
        (*B)[i] = generateRandomB(k);
        for (int j = 0; j < n; ++j) {
            A[i][j] = 0.0; // Acesso direto, pois A é **A
        }
        for (int d = 0; d < k; ++d) {
            int j = i - offset + d;
            if (j >= 0 && j < n) {
                A[i][j] = generateRandomA(i, j, k); // Acesso direto
            }
        }
    }
}

// Esta função espera real_t *A e usa A[i * n + j]
void genSimetricaPositiva(real_t *A, real_t *b, int n, int k, 
			              real_t **ASP, real_t **bsp, rtime_t *tempo)
{
    rtime_t start_time = timestamp();

    real_t *AT = (real_t *) malloc(n * n * sizeof(real_t));
    *ASP = (real_t *) malloc(n * n * sizeof(real_t));
    *bsp = (real_t *) malloc(n * sizeof(real_t));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            AT[i * n + j] = A[j * n + i];
        }
    }
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            real_t sum = 0.0;
            for (int l = 0; l < n; ++l) {
                sum += AT[i * n + l] * A[l * n + j];
            }
            (*ASP)[i * n + j] = sum;
        }
    }

    for (int i = 0; i < n; ++i) {
        real_t sum = 0.0;
        for (int j = 0; j < n; ++j) {
            sum += AT[i * n + j] * b[j];
        }
        (*bsp)[i] = sum;
    }

    free(AT);
    *tempo = timestamp() - start_time;
}

// Esta função espera real_t *A
void geraDLU (real_t *A, int n, int k,
	           real_t **D, real_t **L, real_t **U, rtime_t *tempo)
{
    rtime_t start_time = timestamp();

    if (D != NULL) {
        *D = (real_t *) malloc(n * sizeof(real_t));
        for (int i = 0; i < n; ++i) {
            (*D)[i] = A[i * n + i];
        }
    }

    if (L != NULL) *L = NULL;
    if (U != NULL) *U = NULL;

    *tempo = timestamp() - start_time;
}

// Esta função espera real_t *A
real_t calcResiduoSL (real_t *A, real_t *b, real_t *X,
		              int n, int k, rtime_t *tempo)
{
    rtime_t start_time = timestamp();
    real_t *r = calloc(n, sizeof(real_t));
    real_t norma_L2 = 0.0;

    for (int i = 0; i < n; i++) {
        real_t Ax_i = 0.0;
        for (int j = 0; j < n; j++) {
            Ax_i += A[i * n + j] * X[j];
        }
        r[i] = b[i] - Ax_i;
    }
    
    for (int i = 0; i < n; i++) {
        norma_L2 += r[i] * r[i];
    }
    
    free(r);
    *tempo = timestamp() - start_time;
    return sqrt(norma_L2);
}