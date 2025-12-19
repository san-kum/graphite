#ifndef CONVERGENCE_H
#define CONVERGENCE_H

typedef struct {
  double cost_threshold;
  double gradient_threshold;
  int max_iterations;
} ConvergenceConfig;

int check_convergence(double prev_cost, double curr_cost, double gradient_norm,
                      ConvergenceConfig config);

#endif