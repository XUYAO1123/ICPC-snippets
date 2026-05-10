void solve()
{ // n
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<PII>> g(n);
    for (int i = 0; i < m; i++)
    {
        int a, b, w;
        std::cin >> a >> b >> w;
        a--;
        b--;
        g[a].push_back({b, w});
        if (w >= 0)
            g[b].push_back({a, w});
    }
    std::vector<int> dis(n, std::numeric_limits<int>::max() / 2);
    std::vector<bool> vis(n, false);
    std::vector<int> cnt(n, 0);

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
    if (spfa(0))
        std::cout << "NO\n";
    else
        std::cout << "YES\n";
}