#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include "math/se2.h"

SE2 *generate_trajectory(int num_poses, double step_size, unsigned int seed);

#endif