#include "simulation/trajectory.h"
#include "simulation/noise.h"
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

SE2* generate_trajectory(int num_poses, double step_size, unsigned int seed) {
    init_noise(seed);

    SE2 *trajectory = malloc(num_poses * sizeof(SE2));
    trajectory[0].x = 0.0;
    trajectory[0].y = 0.0;
    trajectory[0].theta = 0.0;

    double radius = 5.0;
    double angular_step = 2.0 * M_PI / 20.0;

    for (int i = 1; i < num_poses; i++) {
        double angle = i * angular_step;
        trajectory[i].x = radius * cos(angle);
        trajectory[i].y = radius * sin(angle);
        trajectory[i].theta = angle + M_PI / 2.0;
    }

    return trajectory;
}
