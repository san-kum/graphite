#include "core/optimizer.h"
#include "graph/pose_graph.h"
#include "math/se2.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void) {
  PoseGraph *graph = pose_graph_create();

  SE2 poses[3] = {{0.0, 0.0, 0.0}, {1.1, 0.1, 0.05}, {2.0, 0.2, 0.1}};

  for (int i = 0; i < 3; i++) {
    Node node = node_create(i, poses[i]);
    pose_graph_add_node(graph, node);
  }

  double info[9] = {100, 0, 0, 0, 100, 0, 0, 0, 50};

  SE2 z01 = {1.0, 0.0, 0.0};
  SE2 z12 = {1.0, 0.0, 0.0};

  Edge e01 = edge_create(0, 1, z01, info);
  Edge e12 = edge_create(1, 2, z12, info);

  pose_graph_add_edge(graph, e01);
  pose_graph_add_edge(graph, e12);

  OptimizerConfig config = {.max_iterations = 50,
                            .cost_threshold = 1e-6,
                            .gradient_threshold = 1e-6,
                            .verbose = 1};

  int result = optimize(graph, config);
  assert(result >= 0);

  for (int i = 0; i < 3; i++) {
    printf("Pose %d: x=%.3f, y=%.3f, theta=%.3f\n", i, graph->nodes[i].pose.x,
           graph->nodes[i].pose.y, graph->nodes[i].pose.theta);
  }

  assert(fabs(graph->nodes[0].pose.x) < 0.01);
  assert(fabs(graph->nodes[0].pose.y) < 0.01);

  pose_graph_destroy(graph);

  printf("Optimizer tests passed\n");
  return 0;
}