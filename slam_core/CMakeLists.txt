set(SLAM_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

set(SLAM_SOURCES
    src/math/se2.c
    src/math/jacobian.c
    src/math/error.c

    src/graph/node.c
    src/graph/edge.c
    src/graph/pose_graph.c

    src/util/matrix.c
    src/util/logging.c
    src/util/matrix_utils.c

    src/core/linear_solver.c
    src/core/convergence.c
    src/core/optimizer.c

    src/simulation/trajectory.c
    src/simulation/noise.c
    src/simulation/constraint_gen.c
)

add_library(slam_core STATIC ${SLAM_SOURCES})

target_include_directories(slam_core
    PUBLIC ${SLAM_INCLUDE_DIR}
)

target_link_libraries(slam_core
    m
)

# --------------------------------------------------
# Tests
# --------------------------------------------------
enable_testing()

add_executable(test_se2
    tests/test_se2.c
)
target_link_libraries(test_se2 slam_core)
add_test(NAME test_se2 COMMAND test_se2)

add_executable(test_jacobian
    tests/test_jacobian.c
)
target_link_libraries(test_jacobian slam_core)
add_test(NAME test_jacobian COMMAND test_jacobian)

add_executable(test_pose_graph
    tests/test_pose_graph.c
)
target_link_libraries(test_pose_graph slam_core)
add_test(NAME test_pose_graph COMMAND test_pose_graph)

add_executable(test_optimizer
    tests/test_optimizer.c
)
target_link_libraries(test_optimizer slam_core)
add_test(NAME test_optimizer COMMAND test_optimizer)