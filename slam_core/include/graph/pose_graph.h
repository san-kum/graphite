#ifndef POSE_GRAPH_H
#define POSE_GRAPH_H

#include "edge.h"
#include "node.h"

typedef struct {
  Node *nodes;
  int num_nodes;
  int capacity_nodes;

  Edge *edges;
  int num_edges;
  int capacity_edges;
} PoseGraph;

PoseGraph *pose_graph_create(void);
void pose_graph_destroy(PoseGraph *graph);
int pose_graph_add_node(PoseGraph *graph, Node node);
int pose_graph_add_edge(PoseGraph *graph, Edge edge);
Node *pose_graph_get_node(PoseGraph *graph, int id);
void pose_graph_export_csv(PoseGraph *graph, const char *filename);

#endif