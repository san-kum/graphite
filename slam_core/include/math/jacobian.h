#ifndef JACOBIAN_H
#define JACOBIAN_H

#include "se2.h"

void compute_jacobians(SE2 xi, SE2 xj, SE2 zij, double *Ji, double *Jj);

#endif