#ifndef CONSTRAINT_GEN_H
#define CONSTRAINT_GEN_H

#include "graph/pose_graph.h"
#include "math/se2.h"

int generate_constraints(PoseGraph *graph, SE2 *ground_truth, int num_poses,
                          double noise_stddev, int loop_closure_distance);

#endif