#include "math/se2.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

#define EPS 1e-9

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int main(void) {
  SE2 p1 = {1.0, 2.0, M_PI / 4.0};
  SE2 p2 = {0.5, -0.5, M_PI / 6.0};

  SE2 comp = se2_compose(p1, p2);
  SE2 inv = se2_inverse(p1);
  SE2 identity = se2_compose(p1, inv);

  assert(fabs(identity.x) < EPS);
  assert(fabs(identity.y) < EPS);
  assert(fabs(identity.theta) < EPS);

  double angle = 5.0;
  double norm = normalize_angle(angle);
  assert(norm >= -M_PI && norm <= M_PI);

  printf("SE2 tests passed\n");
  return 0;
}
