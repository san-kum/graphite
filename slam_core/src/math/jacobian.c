#include "math/jacobian.h"
#include "math/error.h"
#include <math.h>
#include <string.h>

void compute_jacobians(SE2 xi, SE2 xj, SE2 zij,
                      double *Ji, double *Jj) {
    const double h = 1e-8;

    double e0[3];
    compute_error(xi, xj, zij, e0);

    for (int i = 0; i < 3; i++) {
        double delta[3] = {0, 0, 0};
        delta[i] = h;

        SE2 xi_plus = se2_oplus(xi, delta);
        double e_plus[3];
        compute_error(xi_plus, xj, zij, e_plus);

        for (int j = 0; j < 3; j++) {
            Ji[j * 3 + i] = (e_plus[j] - e0[j]) / h;
        }
    }

    for (int i = 0; i < 3; i++) {
        double delta[3] = {0, 0, 0};
        delta[i] = h;

        SE2 xj_plus = se2_oplus(xj, delta);
        double e_plus[3];
        compute_error(xi, xj_plus, zij, e_plus);

        for (int j = 0; j < 3; j++) {
            Jj[j * 3 + i] = (e_plus[j] - e0[j]) / h;
        }
    }
}
