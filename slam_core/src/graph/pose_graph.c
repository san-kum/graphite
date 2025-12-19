#include "graph/pose_graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

PoseGraph *pose_graph_create(void) {
  PoseGraph *graph = malloc(sizeof(PoseGraph));
  if (!graph) return NULL;
  graph->capacity_nodes = 100;
  graph->capacity_edges = 500;
  graph->num_nodes = 0;
  graph->num_edges = 0;
  graph->nodes = malloc(graph->capacity_nodes * sizeof(Node));
  if (!graph->nodes) {
    free(graph);
    return NULL;
  }
  graph->edges = malloc(graph->capacity_edges * sizeof(Edge));
  if (!graph->edges) {
    free(graph->nodes);
    free(graph);
    return NULL;
  }
  return graph;
}

void pose_graph_destroy(PoseGraph *graph) {
  free(graph->nodes);
  free(graph->edges);
  free(graph);
}

int pose_graph_add_node(PoseGraph *graph, Node node) {
  if (graph->num_nodes >= graph->capacity_nodes) {
    graph->capacity_nodes *= 2;
    Node *new_nodes = realloc(graph->nodes, graph->capacity_nodes * sizeof(Node));
    if (!new_nodes) {
      return -1;
    }
    graph->nodes = new_nodes;
  }
  graph->nodes[graph->num_nodes++] = node;
  return 0;
}

int pose_graph_add_edge(PoseGraph *graph, Edge edge) {
  if (graph->num_edges >= graph->capacity_edges) {
    graph->capacity_edges *= 2;
    Edge *new_edges = realloc(graph->edges, graph->capacity_edges * sizeof(Edge));
    if (!new_edges) {
      return -1;
    }
    graph->edges = new_edges;
  }
  graph->edges[graph->num_edges++] = edge;
  return 0;
}

Node *pose_graph_get_node(PoseGraph *graph, int id) {
  for (int i = 0; i < graph->num_nodes; i++) {
    if (graph->nodes[i].id == id) {
      return &graph->nodes[i];
    }
  }
  return NULL;
}

void pose_graph_export_csv(PoseGraph *graph, const char *filename) {
  FILE *f = fopen(filename, "w");
  if (!f)
    return;

  fprintf(f, "type,id1,id2,x,y,theta\n");
  for (int i = 0; i < graph->num_nodes; i++) {
    fprintf(f, "node,%d,,%f,%f,%f\n", graph->nodes[i].id,
            graph->nodes[i].pose.x, graph->nodes[i].pose.y,
            graph->nodes[i].pose.theta);
  }

  for (int i = 0; i < graph->num_edges; i++) {
    fprintf(f, "edge,%d,%d,,,\n", graph->edges[i].from, graph->edges[i].to);
  }

  fclose(f);
}
