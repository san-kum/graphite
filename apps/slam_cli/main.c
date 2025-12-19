#include "core/optimizer.h"
#include "graph/pose_graph.h"
#include "simulation/trajectory.h"
#include "simulation/constraint_gen.h"
#include "simulation/noise.h"
#include "util/logging.h"
#include "math/error.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    log_info("SLAM Core - Pose Graph Optimization");

    int num_poses = 50;
    double step_size = 1.0;
    double noise_stddev = 0.05;
    unsigned int seed = 42;

    log_info("Generating ground truth trajectory: %d poses", num_poses);
    SE2 *ground_truth = generate_trajectory(num_poses, step_size, seed);

    PoseGraph *graph = pose_graph_create();
    if (!graph) {
        log_error("Failed to create pose graph.");
        return 1;
    }

    for (int i = 0; i < num_poses; i++) {
        SE2 noisy_pose = ground_truth[i];
        if (i > 0) {
            noisy_pose.x += randn(0.0, noise_stddev * 0.5);
            noisy_pose.y += randn(0.0, noise_stddev * 0.5);
            noisy_pose.theta += randn(0.0, noise_stddev * 0.25);
        }
        Node node = node_create(i, noisy_pose);
        if (pose_graph_add_node(graph, node) != 0) {
            log_error("Failed to add node %d to graph.", i);
            pose_graph_destroy(graph);
            free(ground_truth);
            return 1;
        }
    }

    log_info("Generating constraints");
    if (generate_constraints(graph, ground_truth, num_poses, noise_stddev, 10) != 0) {
        log_error("Failed to generate constraints.");
        pose_graph_destroy(graph);
        free(ground_truth);
        return 1;
    }

    log_info("Graph: %d nodes, %d edges", graph->num_nodes, graph->num_edges);

    pose_graph_export_csv(graph, "graph_before.csv");
    log_info("Exported initial graph to graph_before.csv");

    OptimizerConfig config = {
        .max_iterations = 100,
        .cost_threshold = 1e-6,
        .gradient_threshold = 1e-6,
        .verbose = 1
    };

    log_info("Starting optimization");
    int result = optimize(graph, config);

    if (result < 0) {
        log_error("Optimization failed");
        pose_graph_destroy(graph);
        free(ground_truth);
        return 1;
    }

    log_info("Optimization completed in %d iterations", result);

    pose_graph_export_csv(graph, "graph_after.csv");
    log_info("Exported optimized graph to graph_after.csv");

    double final_cost = 0.0;
    for (int e = 0; e < graph->num_edges; e++) {
        Edge *edge = &graph->edges[e];
        Node *ni = pose_graph_get_node(graph, edge->from);
        Node *nj = pose_graph_get_node(graph, edge->to);

        if (!ni || !nj) continue;

        double error[3];
        compute_error(ni->pose, nj->pose, edge->measurement, error);

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                final_cost += error[i] * edge->information[i * 3 + j] * error[j];
            }
        }
    }
    final_cost *= 0.5;

    log_info("Final cost: %.6f", final_cost);
    log_info("Average error per edge: %.6f", final_cost / graph->num_edges);

    pose_graph_destroy(graph);
    free(ground_truth);

    log_info("Done");
    return 0;
}
