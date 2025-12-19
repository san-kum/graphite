#include "util/matrix_utils.h"
#include <string.h>

void multiply_3x3_3x3(const double *A, const double *B, double *C) {
    memset(C, 0, 9 * sizeof(double));
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                C[i * 3 + j] += A[i * 3 + k] * B[k * 3 + j];
            }
        }
    }
}

void transpose_3x3(const double *A, double *B) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            B[i * 3 + j] = A[j * 3 + i];
        }
    }
}

void multiply_3x3_3x3_at_b(const double *A, const double *B, double *C) {
    memset(C, 0, 9 * sizeof(double));
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                C[i * 3 + j] += A[k * 3 + i] * B[k * 3 + j];
            }
        }
    }
}

void multiply_3x3_3x1(const double *A, const double *b_vec, double *c_vec) {
    memset(c_vec, 0, 3 * sizeof(double));
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            c_vec[i] += A[i * 3 + j] * b_vec[j];
        }
    }
}
