#ifndef SE2_H
#define SE2_H

typedef struct {
  double x;
  double y;
  double theta;
} SE2;

double normalize_angle(double angle);
SE2 se2_compose(SE2 a, SE2 b);
SE2 se2_inverse(SE2 pose);
SE2 se2_oplus(SE2 pose, const double *delta);
void se2_to_array(SE2 pose, double *arr);
SE2 se2_from_array(const double *arr);

#endif