#include "graph/node.h"

Node node_create(int id, SE2 pose) {
  Node node;
  node.id = id;
  node.pose = pose;
  node.fixed = 0;
  return node;
}