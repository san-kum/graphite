#include "simulation/constraint_gen.h"
#include "math/se2.h"
#include "simulation/noise.h"
#include "util/logging.h"
#include <math.h>

int generate_constraints(PoseGraph *graph, SE2 *ground_truth, int num_poses,
                          double noise_stddev, int loop_closure_distance) {
  double info[9] = {100.0, 0.0, 0.0, 0.0, 100.0, 0.0, 0.0, 0.0, 50.0};

  int odometry_count = 0;
  for (int i = 0; i < num_poses - 1; i++) {
    SE2 gt_i_inv = se2_inverse(ground_truth[i]);
    SE2 relative = se2_compose(gt_i_inv, ground_truth[i + 1]);

    SE2 noisy;
    noisy.x = relative.x + randn(0.0, noise_stddev);
    noisy.y = relative.y + randn(0.0, noise_stddev);
    noisy.theta = relative.theta + randn(0.0, noise_stddev * 0.5);

    Edge edge = edge_create(i, i + 1, noisy, info);
    if (pose_graph_add_edge(graph, edge) != 0) {
      log_error("Failed to add odometry edge %d->%d", i, i + 1);
      return -1;
    }
    odometry_count++;
  }

  int loop_closure_count = 0;
  for (int i = 0; i < num_poses; i++) {
    for (int j = i + loop_closure_distance; j < num_poses; j++) {
      double dx = ground_truth[j].x - ground_truth[i].x;
      double dy = ground_truth[j].y - ground_truth[i].y;
      double dist = sqrt(dx * dx + dy * dy);

      if (dist < 2.0) {
        SE2 gt_i_inv = se2_inverse(ground_truth[i]);
        SE2 relative = se2_compose(gt_i_inv, ground_truth[j]);

        SE2 noisy;
        noisy.x = relative.x + randn(0.0, noise_stddev * 2.0);
        noisy.y = relative.y + randn(0.0, noise_stddev * 2.0);
        noisy.theta = relative.theta + randn(0.0, noise_stddev);

        Edge edge = edge_create(i, j, noisy, info);
        if (pose_graph_add_edge(graph, edge) != 0) {
          log_error("Failed to add loop closure edge %d->%d", i, j);
          return -1;
        }
        loop_closure_count++;
      }
    }
  }

  log_info("Generated %d odometry constraints, %d loop closures",
           odometry_count, loop_closure_count);
  return 0;
}
