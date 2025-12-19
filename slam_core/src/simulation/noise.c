#include "simulation/noise.h"
#include <math.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static unsigned int noise_seed = 0;

void init_noise(unsigned int seed) {
  noise_seed = seed;
  srand(seed);
}

double randn(double mean, double stddev) {
  double u1 = (rand() + 1.0) / (RAND_MAX + 1.0);
  double u2 = (rand() + 1.0) / (RAND_MAX + 1.0);
  double z = sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
  return mean + stddev * z;
}
