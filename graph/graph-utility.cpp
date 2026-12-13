tuple<int, int, int> tree_diameter(const vector<vector<int>>& g) {
    vector<int> dist(g.size());
    auto farthest = [&](int start) {
        fill(dist.begin(), dist.end(), -1);
        queue<int> q;
        dist[start] = 0;
        q.push(start);

        int far = start;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int u : g[v]) {
                if (dist[u] != -1) continue;
                dist[u] = dist[v] + 1;
                q.push(u);
                if (dist[u] > dist[far]) far = u;
            }
        }
        return far;
    };

    int u = farthest(0);
    int v = farthest(u);
    return {u, v, dist[v]};
}
vector<int> tree_path(const vector<vector<int>>& g, int u, int v) {
    vector<int> parent(g.size(), -1);
    queue<int> q;
    parent[u] = u;
    q.push(u);

    while (!q.empty() && parent[v] == -1) {
        int x = q.front(); q.pop();
        for (int y : g[x]) {
            if (parent[y] != -1) continue;
            parent[y] = x;
            q.push(y);
        }
    }

    if (parent[v] == -1) return {};
    vector<int> path;
    for (int x = v; x != u; x = parent[x]) path.push_back(x);
    path.push_back(u);
    reverse(path.begin(), path.end());
    return path;
}
// Undirected: requires a simple graph with at most one cycle per connected component.
// Directed: requires at most one directed cycle per weakly connected component.
vector<vector<int>> find_cycles(const vector<vector<int>>& g, bool directed = false) {
    int n = (int)g.size();
    vector<int> state(n, -1);
    vector<vector<int>> cycles;
    auto f = [&](auto f, int v, int p = -1) -> int {
        if (state[v] == 1) {
            cycles.emplace_back();
            return v;
        }
        if (state[v] == 2) return -1;
        state[v] = 1;
        int res = -1;
        for (auto u : g[v]) {
            if (!directed && u == p) continue;
            int r = f(f, u, v);
            if (r != -1) res = r;
        }
        if (res != -1) cycles.back().push_back(v);
        state[v] = 2;
        if (v == res) res = -1;
        return res;
    };

    for (int sv = 0; sv < n; sv++) {
        if (state[sv] != -1) continue;
        f(f, sv);
    } 

    if (directed) {
        for (auto& cycle : cycles) reverse(cycle.begin(), cycle.end());
    }
    return cycles;
}
