#ifndef MATRIX_UTILS_H
#define MATRIX_UTILS_H

void multiply_3x3_3x3(const double *A, const double *B, double *C);
void transpose_3x3(const double *A, double *B);
void multiply_3x3_3x3_at_b(const double *A, const double *B, double *C);
void multiply_3x3_3x1(const double *A, const double *b_vec, double *c_vec);

#endif
