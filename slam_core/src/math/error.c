#include "math/error.h"
#include "math/se2.h"

void compute_error(SE2 xi, SE2 xj, SE2 zij, double *error) {
  SE2 xi_inv = se2_inverse(xi);
  SE2 xi_inv_xj = se2_compose(xi_inv, xj);
  SE2 zij_inv = se2_inverse(zij);
  SE2 e = se2_compose(zij_inv, xi_inv_xj);

  error[0] = e.x;
  error[1] = e.y;
  error[2] = normalize_angle(e.theta);
}