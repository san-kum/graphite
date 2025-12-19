#ifndef MATRIX_H
#define MATRIX_H

typedef struct {
  double *data;
  int *row_ptr;
  int *col_idx;
  int n;
  int nnz;
} SparseMatrix;

SparseMatrix *sparse_matrix_create(int n, int nnz_estimate);
void sparse_matrix_destroy(SparseMatrix *mat);
void sparse_matrix_add_block(SparseMatrix *mat, int i, int j,
                             const double *block);
void sparse_matrix_finalize(SparseMatrix *mat);

#endif