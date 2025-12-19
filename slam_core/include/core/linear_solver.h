#ifndef LINEAR_SOLVER_H
#define LINEAR_SOLVER_H

#define DBL_MIN_EPSILON 1e-10

int solve_cholesky(int n, double *H, double *b, double *x);

#endif
