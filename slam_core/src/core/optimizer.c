#include "core/optimizer.h"
#include "core/linear_solver.h"
#include "math/error.h"
#include "math/jacobian.h"
#include "util/logging.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static double compute_cost(PoseGraph *graph)
{
    double cost = 0.0;

    for (int e = 0; e < graph->num_edges; e++)
    {
        Edge *edge = &graph->edges[e];
        Node *ni = pose_graph_get_node(graph, edge->from);
        Node *nj = pose_graph_get_node(graph, edge->to);

        if (!ni || !nj)
            continue;

        double error[3];
        compute_error(ni->pose, nj->pose, edge->measurement, error);

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                cost += error[i] * edge->information[i * 3 + j] * error[j];
            }
        }
    }

    return 0.5 * cost;
}

int optimize(PoseGraph *graph, OptimizerConfig config)
{
    int n = graph->num_nodes;
    int state_dim = 3 * n;

    double *H = calloc(state_dim * state_dim, sizeof(double));
    if (!H)
        return -1;
    double *b = calloc(state_dim, sizeof(double));
    if (!b)
    {
        free(H);
        return -1;
    }
    double *delta = calloc(state_dim, sizeof(double));
    if (!delta)
    {
        free(H);
        free(b);
        return -1;
    }
    double *state_backup = malloc(state_dim * sizeof(double));
    if (!state_backup)
    {
        free(H);
        free(b);
        free(delta);
        return -1;
    }

    graph->nodes[0].fixed = 1;

    Node **edge_nodes = malloc(graph->num_edges * 2 * sizeof(Node *));
    if (!edge_nodes)
    {
        free(H);
        free(b);
        free(delta);
        free(state_backup);
        return -1;
    }
    for (int e = 0; e < graph->num_edges; e++)
    {
        edge_nodes[e * 2] = pose_graph_get_node(graph, graph->edges[e].from);
        edge_nodes[e * 2 + 1] = pose_graph_get_node(graph, graph->edges[e].to);
    }

    double prev_cost = compute_cost(graph);
    double lambda = 1e-3;
    int consecutive_failures = 0;
    int successful_iterations = 0;

    for (int iter = 0; iter < config.max_iterations; iter++)
    {
        memset(H, 0, state_dim * state_dim * sizeof(double));
        memset(b, 0, state_dim * sizeof(double));

        for (int i = 0; i < n; i++)
        {
            se2_to_array(graph->nodes[i].pose, &state_backup[i * 3]);
        }

        for (int e = 0; e < graph->num_edges; e++)
        {
            Edge *edge = &graph->edges[e];
            Node *ni = edge_nodes[e * 2];
            Node *nj = edge_nodes[e * 2 + 1];

            if (!ni || !nj)
            {
                log_error("Node not found for edge %d -> %d at iteration %d. From ID: %d, To ID: %d",
                          e,
                          e,
                          iter,
                          edge->from,
                          edge->to);
                free(edge_nodes);
                free(H);
                free(b);
                free(delta);
                free(state_backup);
                return -1;
            }

            double error[3];
            compute_error(ni->pose, nj->pose, edge->measurement, error);

            double Ji[9], Jj[9];
            compute_jacobians(ni->pose, nj->pose, edge->measurement, Ji, Jj);

            double Omega_e[3];
            for (int i = 0; i < 3; i++)
            {
                Omega_e[i] = 0.0;
                for (int j = 0; j < 3; j++)
                {
                    Omega_e[i] += edge->information[i * 3 + j] * error[j];
                }
            }


            double Hii[9], Hij[9], Hjj[9];
#include "util/matrix_utils.h"
            double J_t[9];
            transpose_3x3(Ji, J_t);
            double Jt_Omega[9];
            multiply_3x3_3x3(J_t, (double *)edge->information, Jt_Omega);

            multiply_3x3_3x3(Jt_Omega, Ji, Hii);
            multiply_3x3_3x3(Jt_Omega, Jj, Hij);

            transpose_3x3(Jj, J_t);
            multiply_3x3_3x3(J_t, (double *)edge->information, Jt_Omega);
            multiply_3x3_3x3(Jt_Omega, Jj, Hjj);

            int base_i = (int)(ni - graph->nodes) * 3;
            int base_j = (int)(nj - graph->nodes) * 3;

            for (int i = 0; i < 3; i++)
            {
                for (int j = 0; j < 3; j++)
                {
                    H[(base_i + i) * state_dim + (base_i + j)] += Hii[i * 3 + j];
                    H[(base_i + i) * state_dim + (base_j + j)] += Hij[i * 3 + j];
                    H[(base_j + i) * state_dim + (base_i + j)] += Hij[j * 3 + i];
                    H[(base_j + i) * state_dim + (base_j + j)] += Hjj[i * 3 + j];
                }
            }

            double bi_vec[3], bj_vec[3];
            multiply_3x3_3x1(Jt_Omega, Omega_e, bj_vec);

            transpose_3x3(Ji, J_t);
            multiply_3x3_3x3(J_t, (double *)edge->information, Jt_Omega);
            multiply_3x3_3x1(Jt_Omega, Omega_e, bi_vec);

            for (int i = 0; i < 3; i++)
            {
                b[base_i + i] -= bi_vec[i];
                b[base_j + i] -= bj_vec[i];
            }
        }

        double gradient_norm = 0.0;
        for (int i = 3; i < state_dim; i++)
        {
            gradient_norm += b[i] * b[i];
        }
        gradient_norm = sqrt(gradient_norm);

        for (int i = 3; i < state_dim; i++)
        {
            H[i * state_dim + i] += lambda;
        }

        for (int k = 0; k < n; k++)
        {
            if (graph->nodes[k].fixed)
            {
                int base = k * 3;
                for (int i = 0; i < 3; i++)
                {
                    int idx = base + i;
                    for (int j = 0; j < state_dim; j++)
                    {
                        H[idx * state_dim + j] = 0.0;
                        H[j * state_dim + idx] = 0.0;
                    }
                    H[idx * state_dim + idx] = 1.0;
                    b[idx] = 0.0;
                }
            }
        }

        if (solve_cholesky(state_dim, H, b, delta) != 0)
        {
            log_error("Linear solver failed at iteration %d", iter);
            free(edge_nodes);
            free(H);
            free(b);
            free(delta);
            free(state_backup);
            return -1;
        }

        for (int i = 0; i < n; i++)
        {
            if (!graph->nodes[i].fixed)
            {
                graph->nodes[i].pose = se2_oplus(graph->nodes[i].pose, &delta[i * 3]);
            }
        }

        double curr_cost = compute_cost(graph);

        if (config.verbose && iter % 5 == 0)
        {
            log_info("Iter %d: cost = %.6f -> %.6f, |g| = %.6e, lambda = %.6e",
                     iter,
                     prev_cost,
                     curr_cost,
                     gradient_norm,
                     lambda);
        }

        if (curr_cost > prev_cost)
        {
            for (int i = 0; i < n; i++)
            {
                graph->nodes[i].pose = se2_from_array(&state_backup[i * 3]);
            }
            lambda *= 10.0;
            consecutive_failures++;
            if (consecutive_failures > 20)
            {
                if (config.verbose)
                {
                    log_info("Converged (stalled) at iteration %d", iter);
                }
                free(edge_nodes);
                free(H);
                free(b);
                free(delta);
                free(state_backup);
                return successful_iterations;
            }
            continue;
        }
        else
        {
            lambda *= 0.5;
            if (lambda < 1e-9)
                lambda = 1e-9;
            consecutive_failures = 0;
            successful_iterations = iter;
        }

        double cost_change = fabs(prev_cost - curr_cost);
        double relative_change = cost_change / (prev_cost + 1e-10);

        if (relative_change < 1e-6 && gradient_norm < 1e-4)
        {
            if (config.verbose)
            {
                log_info("Converged at iteration %d", iter);
                log_info("Final: cost = %.6f, |g| = %.6e", curr_cost, gradient_norm);
            }
            free(edge_nodes);
            free(H);
            free(b);
            free(delta);
            free(state_backup);
            return iter;
        }

        prev_cost = curr_cost;
    }

    if (config.verbose)
    {
        log_info("Reached maximum iterations");
    }

    free(edge_nodes);
    free(H);
    free(b);
    free(delta);
    free(state_backup);
    return config.max_iterations;
}
