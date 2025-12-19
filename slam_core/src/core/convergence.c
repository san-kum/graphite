#include "core/convergence.h"
#include <math.h>

int check_convergence(double prev_cost, double curr_cost, double gradient_norm,
                      ConvergenceConfig config) {
  double cost_change = fabs(prev_cost - curr_cost);

  if (cost_change < config.cost_threshold &&
      gradient_norm < config.gradient_threshold) {
    return 1;
  }

  return 0;
}