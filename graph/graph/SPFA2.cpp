void solve()
{ // n+1
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<PII>> g(n + 1);
    for (int i = 0; i < m; i++)
    {
        // a-b<=w
        int a, b, w;
        std::cin >> a >> b >> w;
        g[b].push_back({a, w});
    }
    for (int i = 1; i <= n; i++)
    {
        g[0].push_back({i, 0});
    }
    std::vector<int> dis(n + 1, std::numeric_limits<int>::max() / 2);
    std::vector<bool> vis(n + 1, false);
    std::vector<int> cnt(n + 1, 0);

    auto spfa = [&](int s = 0)
    {
        dis[s] = 0;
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
                if (dis[u] + w < dis[v])
                {
                    dis[v] = dis[u] + w;
                    if (!vis[v])
                    {
                        vis[v] = true;
                        q.push(v);
                        cnt[v]++;
                        if (cnt[v] >= n + 1)
                        { //
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    };
    if (spfa(0))
    {
        for (int i = 1; i <= n; i++)
            std::cout << dis[i] << ' ';
    }
    else
    {
        std::cout << "NO\n";
    }
}