void solve()
{ // n+1
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<PII>> g(n + 1);
    for (int i = 0; i < m; i++)
    {
        int a, b, w;
        std::cin >> a >> b >> w;
        g[a].push_back({b, w});
    }
    for (int i = 1; i <= n; i++)
        g[0].push_back({i, 0});
    std::vector<int> h(n + 1, std::numeric_limits<int>::max() / 2);
    std::vector<bool> vis(n + 1, false);
    std::vector<int> cnt(n + 1, 0);
    auto spfa = [&](int s = 0)
    {
        h[s] = 0;
        vis[s] = true;
        std::queue<int> q;
        q.push(s);
        while (q.size())
        {
            auto u = q.front();
            q.pop();
            vis[u] = false;
            for (auto [v, w] : g[u])
            {
                if (h[u] + w < h[v])
                {
                    h[v] = h[u] + w;
                    if (!vis[v])
                    {
                        vis[v] = true;
                        q.push(v);
                        cnt[v]++;
                        if (cnt[v] >= n)
                        {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    };
    if (!spfa(0))
    {
        std::cout << "-1\n";
        return;
    }
    for (int u = 1; u <= n; u++)
    {
        for (auto &[v, w] : g[u])
        {
            w += h[u] - h[v];
        }
    }
    std::vector<int> dis;
    auto dijkstra = [&](int s = 1) -> void
    {
        dis.assign(n + 1, std::numeric_limits<int>::max() / 2);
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
    for (int i = 1; i <= n; i++)
    {
        dijkstra(i);
        for (int j = 1; j <= n; j++)
        {
            if (dis[j] == std::numeric_limits<int>::max() / 2)
            {
                // dis[i][j]=INF
            }
            else
            {
                // dis[i][j]=dis[j]+h[j]-h[i]
            }
        }
    }
}