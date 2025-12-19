#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "convergence.h"
#include "graph/pose_graph.h"

typedef struct {
  int max_iterations;
  double cost_threshold;
  double gradient_threshold;
  int verbose;
} OptimizerConfig;

int optimize(PoseGraph *graph, OptimizerConfig config);

#endif