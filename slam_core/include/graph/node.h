#ifndef NODE_H
#define NODE_H

#include "math/se2.h"

typedef struct {
  int id;
  SE2 pose;
  int fixed;
} Node;

Node node_create(int id, SE2 pose);

#endif