std::vector<int> dis(n + 1, std::numeric_limits<int>::max() / 2);
auto dijkstra = [&](int s = 1) -> void { // n+1
    using PII = pair<int, int>;
    std::priority_queue<PII, std::vector<PII>, std::greater<PII>> q;
    q.emplace(0, s);
    dis[s] = 0;
    std::vector<bool> vis(n + 1, false);
    while (!q.empty())
    {
        auto u = q.top().second;
        q.pop();
        if (vis[u])
            continue;
        vis[u] = true;
        for (auto e : g[u])
        {
            int v, w;
            std::tie(v, w) = e;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                q.emplace(dis[v], v);
            }
        }
    }
};