#include <iostream>  // For standard input/output (cin, cout)
#include <vector>    // For dynamic arrays (adjacency list, distance array)
#include <queue>     // For std::priority_queue (min-heap)
#include <limits>    // For std::numeric_limits (representing infinity)

using namespace std;

/**
 * Class representing the city's network of supply stations and connecting roads.
 * Encapsulates graph storage, blocked station tracking, and shortest-path routing.
 */
class SupplyNetwork {
private:
    // Represents a directed edge in our adjacency list
    struct Edge {
        int to;             // Destination station ID
        long long weight;   // Travel time along this road (64-bit to prevent overflow)
    };

    int num_stations;                // Total number of stations (1 to N)
    vector<vector<Edge>> adj;        // Adjacency list: adj[u] holds all roads connected to station u
    vector<bool> blocked;            // Lookup table: blocked[i] is true if station i cannot be visited

public:
    /**
     * Constructor: Initializes the network for 'n' stations.
     * Uses 1-based indexing (size n + 1) to match the problem's station numbering directly.
     */
    SupplyNetwork(int n) : num_stations(n), adj(n + 1), blocked(n + 1, false) {}

    /**
     * Adds an undirected (two-way) road between stations u and v with travel time w.
     */
    void addRoad(int u, int v, long long w) {
        adj[u].push_back({v, w});    // Path from u to v
        adj[v].push_back({u, w});    // Path from v to u
    }

    /**
     * Marks a specific station as blocked so rescue teams cannot pass through it.
     */
    void blockStation(int station) {
        // Bounds check to ensure the station ID is valid
        if (station >= 1 && station <= num_stations) {
            blocked[station] = true;
        }
    }

    /**
     * Computes the minimum travel time from 'start' to 'dest' using Dijkstra's algorithm,
     * completely avoiding any station marked as blocked.
     * 
     * @return Minimum travel time, or -1 if no valid route exists.
     */
    long long findShortestTime(int start, int dest) const {
        // Edge case: if either endpoint is blocked, no valid route can exist
        if (blocked[start] || blocked[dest]) {
            return -1;
        }

        // Set infinity to the maximum possible value of a 64-bit signed integer
        const long long INF = numeric_limits<long long>::max();
        
        // dist[i] stores the shortest known travel time from 'start' to station 'i'
        vector<long long> dist(num_stations + 1, INF);

        // State represents {cumulative_travel_time, station_id}.
        // Putting travel time first ensures pairs are sorted primarily by distance.
        using State = pair<long long, int>;

        // By default, C++ priority_queue is a max-heap.
        // Specifying 'greater<State>' turns it into a min-heap so the smallest distance is always on top.
        priority_queue<State, vector<State>, greater<State>> pq;

        // Initialize the starting station with 0 travel time
        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            // Extract the unvisited station with the smallest cumulative travel time
            auto [cur_dist, u] = pq.top();
            pq.pop();

            // Early exit: Since all edge weights are positive, the first time we pop 'dest'
            // from the min-heap, we are guaranteed to have found the optimal shortest path.
            if (u == dest) {
                return cur_dist;
            }

            // Lazy deletion check: If we already found a faster path to 'u' before this
            // queue entry was popped, this entry is outdated and should be ignored.
            if (cur_dist > dist[u]) {
                continue;
            }

            // Explore all roads connected to station 'u' (Edge Relaxation)
            for (const auto& edge : adj[u]) {
                int v = edge.to;

                // Only consider neighbor 'v' if it is not blocked
                if (!blocked[v]) {
                    long long new_dist = cur_dist + edge.weight;

                    // If traveling through 'u' gives a strictly faster route to 'v', update it
                    if (new_dist < dist[v]) {
                        dist[v] = new_dist;
                        pq.push({new_dist, v});
                    }
                }
            }
        }

        // If the queue empties without ever reaching 'dest', no valid path exists
        return -1;
    }
};

int main() {
    // Decouple C++ streams from C standard streams and untie cin from cout.
    // This drastically speeds up I/O for large inputs (up to 200,000 lines).
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    // Read number of stations (n) and roads (m); exit cleanly if input is empty
    if (!(cin >> n >> m)) return 0;

    // Instantiate the network object
    SupplyNetwork network(n);

    // Read all M roads and populate the graph
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        network.addRoad(u, v, w);
    }

    // Read start station (s), destination station (d), and number of blocked stations (k)
    int s, d, k;
    cin >> s >> d >> k;

    // Read the K blocked stations (loop does not execute if k == 0)
    for (int i = 0; i < k; ++i) {
        int blocked_station;
        cin >> blocked_station;
        network.blockStation(blocked_station);
    }

    // Compute and print the minimum travel time
    cout << network.findShortestTime(s, d) << "\n";

    return 0;
}