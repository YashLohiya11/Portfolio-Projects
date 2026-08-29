#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <queue>
#include <limits>
#include <utility>
#include <stdexcept>
#include <algorithm>

// ============================================================
// Graph - Weighted graph (adjacency list) supporting:
//   - Dijkstra's algorithm  -> single-source shortest paths
//   - Prim's algorithm      -> Minimum Spanning Tree
// Works for both directed and undirected graphs (set flag).
// ============================================================
class Graph {
public:
    struct Edge {
        int to;
        int weight;
    };

    struct MSTEdge {
        int from;
        int to;
        int weight;
    };

private:
    int numVertices;
    bool directed;
    std::vector<std::vector<Edge>> adj;

public:
    explicit Graph(int vertices, bool isDirected = false)
        : numVertices(vertices), directed(isDirected), adj(vertices) {}

    void addEdge(int u, int v, int weight) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices)
            throw std::out_of_range("Graph::addEdge - vertex index out of range");
        adj[u].push_back({v, weight});
        if (!directed) adj[v].push_back({u, weight});
    }

    int vertexCount() const { return numVertices; }

    // Dijkstra's algorithm: returns shortest distance from `source` to every vertex.
    // Unreachable vertices are marked with INT_MAX.
    std::vector<int> dijkstra(int source) const {
        const int INF = std::numeric_limits<int>::max();
        std::vector<int> dist(numVertices, INF);
        dist[source] = 0;

        // min-heap of (distance, vertex)
        using PQItem = std::pair<int, int>;
        std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;
        pq.push({0, source});

        std::vector<bool> visited(numVertices, false);

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (visited[u]) continue;
            visited[u] = true;

            for (const Edge& e : adj[u]) {
                if (dist[u] != INF && dist[u] + e.weight < dist[e.to]) {
                    dist[e.to] = dist[u] + e.weight;
                    pq.push({dist[e.to], e.to});
                }
            }
        }
        return dist;
    }

    // Reconstructs shortest path from source to target using Dijkstra.
    // Returns empty vector if unreachable.
    std::vector<int> shortestPath(int source, int target) const {
        const int INF = std::numeric_limits<int>::max();
        std::vector<int> dist(numVertices, INF);
        std::vector<int> parent(numVertices, -1);
        dist[source] = 0;

        using PQItem = std::pair<int, int>;
        std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;
        pq.push({0, source});
        std::vector<bool> visited(numVertices, false);

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (visited[u]) continue;
            visited[u] = true;
            if (u == target) break;

            for (const Edge& e : adj[u]) {
                if (dist[u] != INF && dist[u] + e.weight < dist[e.to]) {
                    dist[e.to] = dist[u] + e.weight;
                    parent[e.to] = u;
                    pq.push({dist[e.to], e.to});
                }
            }
        }

        if (dist[target] == INF) return {};

        std::vector<int> path;
        for (int at = target; at != -1; at = parent[at])
            path.push_back(at);
        std::reverse(path.begin(), path.end());
        return path;
    }

    // Prim's algorithm: builds a Minimum Spanning Tree starting from vertex 0.
    // Assumes the graph is connected and undirected.
    std::vector<MSTEdge> primMST() const {
        const int INF = std::numeric_limits<int>::max();
        std::vector<int> key(numVertices, INF);
        std::vector<int> parent(numVertices, -1);
        std::vector<bool> inMST(numVertices, false);

        using PQItem = std::pair<int, int>; // (key, vertex)
        std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;

        key[0] = 0;
        pq.push({0, 0});

        while (!pq.empty()) {
            auto [k, u] = pq.top();
            pq.pop();
            if (inMST[u]) continue;
            inMST[u] = true;

            for (const Edge& e : adj[u]) {
                if (!inMST[e.to] && e.weight < key[e.to]) {
                    key[e.to] = e.weight;
                    parent[e.to] = u;
                    pq.push({key[e.to], e.to});
                }
            }
        }

        std::vector<MSTEdge> mst;
        for (int v = 1; v < numVertices; ++v) {
            if (parent[v] != -1)
                mst.push_back({parent[v], v, key[v]});
        }
        return mst;
    }
};

#endif // GRAPH_HPP
