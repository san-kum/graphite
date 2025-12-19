#include "math/error.h"
#include "math/jacobian.h"
#include "math/se2.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

#define EPS 1e-5
#define DELTA 1e-7

int main(void) {
  SE2 xi = {1.0, 2.0, 0.5};
  SE2 xj = {3.0, 4.5, 1.2};
  SE2 zij = {1.8, 2.3, 0.6};

  double Ji[9], Jj[9];
  compute_jacobians(xi, xj, zij, Ji, Jj);

  double error_base[3];
  compute_error(xi, xj, zij, error_base);

  printf("Testing Ji (Jacobian w.r.t xi):\n");
  for (int i = 0; i < 3; i++) {
    double perturb[3] = {0, 0, 0};
    perturb[i] = DELTA;
    SE2 xi_pert = se2_oplus(xi, perturb);

    double error_pert[3];
    compute_error(xi_pert, xj, zij, error_pert);

    for (int j = 0; j < 3; j++) {
      double numerical = (error_pert[j] - error_base[j]) / DELTA;
      double analytical = Ji[j * 3 + i];
      double diff = fabs(numerical - analytical);
      printf("  Ji[%d,%d]: num=%.6f, ana=%.6f, diff=%.6e %s\n", j, i, numerical,
             analytical, diff, diff < EPS ? "OK" : "FAIL");
      if (diff >= EPS) {
        printf("JACOBIAN TEST FAILED!\n");
        return 1;
      }
    }
  }

  printf("\nTesting Jj (Jacobian w.r.t xj):\n");
  for (int i = 0; i < 3; i++) {
    double perturb[3] = {0, 0, 0};
    perturb[i] = DELTA;
    SE2 xj_pert = se2_oplus(xj, perturb);

    double error_pert[3];
    compute_error(xi, xj_pert, zij, error_pert);

    for (int j = 0; j < 3; j++) {
      double numerical = (error_pert[j] - error_base[j]) / DELTA;
      double analytical = Jj[j * 3 + i];
      double diff = fabs(numerical - analytical);
      printf("  Jj[%d,%d]: num=%.6f, ana=%.6f, diff=%.6e %s\n", j, i, numerical,
             analytical, diff, diff < EPS ? "OK" : "FAIL");
      if (diff >= EPS) {
        printf("JACOBIAN TEST FAILED!\n");
        return 1;
      }
    }
  }

  printf("\nJacobian tests passed\n");
  return 0;
}