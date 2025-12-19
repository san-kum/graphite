#include "core/linear_solver.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

int solve_cholesky(int n, double *H, double *b, double *x) {
  double *L = malloc(n * n * sizeof(double));
  if (!L) return -1;
  memset(L, 0, n * n * sizeof(double));

  for (int i = 0; i < n; i++) {
    for (int j = 0; j <= i; j++) {
      double sum = 0.0;
      if (i == j) {
        for (int k = 0; k < j; k++) {
          sum += L[j * n + k] * L[j * n + k];
        }
        double val = H[j * n + j] - sum;
        if (val <= DBL_MIN_EPSILON) {
          free(L);
          return -1;
        }
        L[j * n + j] = sqrt(val);
      } else {
        for (int k = 0; k < j; k++) {
          sum += L[i * n + k] * L[j * n + k];
        }
        if (fabs(L[j * n + j]) < 1e-10) {
          free(L);
          return -1;
        }
        L[i * n + j] = (H[i * n + j] - sum) / L[j * n + j];
      }
    }
  }

  double *y = malloc(n * sizeof(double));
  if (!y) { free(L); return -1; }
  for (int i = 0; i < n; i++) {
    double sum = 0.0;
    for (int j = 0; j < i; j++) {
      sum += L[i * n + j] * y[j];
    }
    y[i] = (b[i] - sum) / L[i * n + i];
  }

  for (int i = n - 1; i >= 0; i--) {
    double sum = 0.0;
    for (int j = i + 1; j < n; j++) {
      sum += L[j * n + i] * x[j];
    }
    x[i] = (y[i] - sum) / L[i * n + i];
  }

  free(L);
  free(y);
  return 0;
}