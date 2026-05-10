void solve()
{ // n+1
    int n, m;
    std::cin >> n >> m;
    vector<vector<int>> dis(n + 1, vector<int>(n + 1, INF));
    for (int i = 1; i <= n; i++)
        dis[i][i] = 0;
    for (int i = 0; i < m; i++)
    {
        int x, y, w;
        std::cin >> x >> y >> w;
        dis[x][y] = std::min(dis[x][y], w);
    }
    auto floyd = [&]()
    {
        for (int k = 1; k <= n; k++)
        {
            for (int i = 1; i <= n; i++)
            {
                for (int j = 1; j <= n; j++)
                {
                    dis[i][j] = std::min(dis[i][j], dis[i][k] + dis[k][j]);
                }
            }
        }
    };
    floyd();
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (dis[i][j] > INF / 2)
                std::cout << "INF ";
            else
                std::cout << dis[i][j] << ' ';
        }
        std::cout << '\n';
    }
}