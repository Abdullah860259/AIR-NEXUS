#include <iostream>
#include <vector>
#include <queue>
#include <limits>

using namespace std;

class SupplyNetwork {
private:
    struct Edge {
        int to;
        long long weight;
    };

    int num_stations;
    vector<vector<Edge>> adj;
    vector<bool> blocked;

public:
    // Constructor to initialize the graph with n stations (1-indexed)
    SupplyNetwork(int n) : num_stations(n), adj(n + 1), blocked(n + 1, false) {}

    // Add a two-way road between u and v with travel time w
    void addRoad(int u, int v, long long w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // Mark a station as temporarily blocked
    void blockStation(int station) {
        if (station >= 1 && station <= num_stations) {
            blocked[station] = true;
        }
    }

    // Dijkstra's algorithm to find minimum travel time from start to dest
    long long findShortestTime(int start, int dest) const {
        if (blocked[start] || blocked[dest]) {
            return -1;
        }

        const long long INF = numeric_limits<long long>::max();
        vector<long long> dist(num_stations + 1, INF);

        // Min-heap storing pairs of {current_distance, station}
        using State = pair<long long, int>;
        priority_queue<State, vector<State>, greater<State>> pq;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [cur_dist, u] = pq.top();
            pq.pop();

            // Reached destination with minimum guaranteed time
            if (u == dest) {
                return cur_dist;
            }

            // Skip stale entries in the priority queue
            if (cur_dist > dist[u]) {
                continue;
            }

            // Relax all unblocked neighbors
            for (const auto& edge : adj[u]) {
                int v = edge.to;
                if (!blocked[v]) {
                    long long new_dist = cur_dist + edge.weight;
                    if (new_dist < dist[v]) {
                        dist[v] = new_dist;
                        pq.push({new_dist, v});
                    }
                }
            }
        }

        // Destination is unreachable
        return -1;
    }
};

int main() {
    // Optimize standard I/O operations for competitive programming constraints
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    SupplyNetwork network(n);

    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        network.addRoad(u, v, w);
    }

    int s, d, k;
    cin >> s >> d >> k;

    for (int i = 0; i < k; ++i) {
        int blocked_station;
        cin >> blocked_station;
        network.blockStation(blocked_station);
    }

    cout << network.findShortestTime(s, d) << "\n";

    return 0;
}