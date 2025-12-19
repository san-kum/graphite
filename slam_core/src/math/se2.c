#include "math/se2.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

double normalize_angle(double angle) {
  while (angle > M_PI)
    angle -= 2.0 * M_PI;
  while (angle < -M_PI)
    angle += 2.0 * M_PI;
  return angle;
}

SE2 se2_compose(SE2 a, SE2 b) {
  SE2 result;
  double c = cos(a.theta);
  double s = sin(a.theta);
  result.x = a.x + c * b.x - s * b.y;
  result.y = a.y + s * b.x + c * b.y;
  result.theta = normalize_angle(a.theta + b.theta);
  return result;
}

SE2 se2_inverse(SE2 pose) {
  SE2 result;
  double c = cos(pose.theta);
  double s = sin(pose.theta);
  result.x = -(c * pose.x + s * pose.y);
  result.y = -(-s * pose.x + c * pose.y);
  result.theta = normalize_angle(-pose.theta);
  return result;
}

SE2 se2_oplus(SE2 pose, const double *delta) {
  SE2 d = {delta[0], delta[1], delta[2]};
  return se2_compose(pose, d);
}

void se2_to_array(SE2 pose, double *arr) {
  arr[0] = pose.x;
  arr[1] = pose.y;
  arr[2] = pose.theta;
}

SE2 se2_from_array(const double *arr) {
  SE2 pose = {arr[0], arr[1], arr[2]};
  return pose;
}