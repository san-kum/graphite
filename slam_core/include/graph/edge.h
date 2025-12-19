#ifndef EDGE_H
#define EDGE_H

#include "math/se2.h"

typedef struct {
  int from;
  int to;
  SE2 measurement;
  double information[9];
} Edge;

Edge edge_create(int from, int to, SE2 measurement, const double *info);

#endif