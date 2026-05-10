void solve()
{ // n+1
    int n, m;
    std::cin >> n >> m;
    vector<vector<int>> g(n + 1, vector<int>(n + 1, INF));
    while (m--)
    {
        int x, y, w;
        std::cin >> x >> y >> w;
        g[x][y] = g[y][x] = std::min(g[x][y], w);
    }
    vector<int> dis(n + 1, INF);
    vector<bool> vis(n + 1, false);
    auto prim = [&]()
    {
        int ans = 0;
        for (int i = 0; i < n; i++)
        {
            int t = -1;
            for (int j = 1; j <= n; j++)
            {
                if (vis[j])
                    continue;
                if (t == -1 || dis[j] < dis[t])
                    t = j;
            }
            vis[t] = true;
            if (i && dis[t] == INF)
                return INF;
            if (i)
                ans += dis[t];
            for (int j = 1; j <= n; j++)
                dis[j] = std::min(dis[j], g[t][j]);
        }
        return ans;
    };
    int t = prim();
    if (t == INF)
        std::cout << "impossible\n";
    else
        std::cout << t << '\n';
}