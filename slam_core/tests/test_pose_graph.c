#include "graph/pose_graph.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
  PoseGraph *graph = pose_graph_create();

  SE2 p1 = {0, 0, 0};
  SE2 p2 = {1, 0, 0};

  Node n1 = node_create(0, p1);
  Node n2 = node_create(1, p2);

  pose_graph_add_node(graph, n1);
  pose_graph_add_node(graph, n2);

  assert(graph->num_nodes == 2);

  double info[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
  SE2 meas = {1, 0, 0};
  Edge edge = edge_create(0, 1, meas, info);

  pose_graph_add_edge(graph, edge);
  assert(graph->num_edges == 1);

  Node *found = pose_graph_get_node(graph, 0);
  assert(found != NULL);
  assert(found->id == 0);

  pose_graph_destroy(graph);

  printf("Pose graph tests passed\n");
  return 0;
}