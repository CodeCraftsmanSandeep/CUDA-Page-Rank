#include "pagerank/config.hpp"
#include "pagerank/graph.hpp"
#include "pagerank/timer.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <utility>
#include <vector>

// Serial PageRank baseline. Each vertex pulls rank from its incoming neighbors.
std::vector<float> pageRank(const IncomingCsr& graph) {
    const int num_nodes = graph.num_nodes;
    std::vector<float> rank(num_nodes, 1.0f / num_nodes);
    std::vector<float> next(num_nodes, 0.0f);

    for (int iter = 0; iter < MAX_ITER; ++iter) {
        for (int v = 0; v < num_nodes; ++v) {
            float sum = 0.0f;
            for (int j = graph.row_ptr[v]; j < graph.row_ptr[v + 1]; ++j) {
                const int u = graph.col_idx[j];
                if (graph.out_degree[u] > 0) {
                    sum += rank[u] / graph.out_degree[u];
                }
            }
            next[v] = (1.0f - DAMPING_FACTOR) / num_nodes + DAMPING_FACTOR * sum;
        }
        rank.swap(next);
    }
    return rank;
}

int main() {
    int num_nodes = 0;
    int num_edges = 0;
    if (scanf("%d %d", &num_nodes, &num_edges) != 2) {
        fprintf(stderr, "Failed to read |V| and |E|\n");
        return 1;
    }

    auto* edges = static_cast<std::pair<int, int>*>(
        malloc(num_edges * sizeof(std::pair<int, int>)));
    for (int i = 0; i < num_edges; ++i) {
        if (scanf("%d %d", &edges[i].first, &edges[i].second) != 2) {
            fprintf(stderr, "Failed to read edge %d\n", i);
            free(edges);
            return 1;
        }
    }

    const IncomingCsr graph = buildIncomingCsr(num_nodes, num_edges, edges);
    const double start_time = rtclock();
    const std::vector<float> rank = pageRank(graph);
    const double end_time = rtclock();

    printPageRank(num_nodes, rank.data());
    printf("Time consumed: %f\n", end_time - start_time);

    free(edges);
    return 0;
}
