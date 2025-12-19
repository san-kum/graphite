#include "util/matrix.h"
#include <stdlib.h>
#include <string.h>

SparseMatrix *sparse_matrix_create(int n, int nnz_estimate) {
  SparseMatrix *mat = malloc(sizeof(SparseMatrix));
  mat->n = n;
  mat->nnz = 0;
  mat->data = calloc(nnz_estimate, sizeof(double));
  mat->row_ptr = calloc(n + 1, sizeof(int));
  mat->col_idx = calloc(nnz_estimate, sizeof(int));
  return mat;
}

void sparse_matrix_destroy(SparseMatrix *mat) {
  free(mat->data);
  free(mat->row_ptr);
  free(mat->col_idx);
  free(mat);
}

void sparse_matrix_add_block(SparseMatrix *mat, int i, int j,
                             const double *block) {
  (void)mat;
  (void)i;
  (void)j;
  (void)block;
}

void sparse_matrix_finalize(SparseMatrix *mat) { (void)mat; }