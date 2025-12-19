#include "graph/edge.h"
#include <string.h>

Edge edge_create(int from, int to, SE2 measurement, const double *info) {
  Edge edge;
  edge.from = from;
  edge.to = to;
  edge.measurement = measurement;
  memcpy(edge.information, info, 9 * sizeof(double));
  return edge;
}