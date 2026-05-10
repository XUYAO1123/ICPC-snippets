const int INF = 1e18;
struct node
{
    int x, y, w;
};
void solve()
{ // n+1
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<node> ver(m);
    for (int i = 0; i < m; i++)
    {
        int x, y, w;
        std::cin >> x >> y >> w;
        ver[i] = {x, y, w};
    }
    std::vector<int> dis(n + 1, INF), backup(n + 1, INF);
    auto Bellman_ford = [&](int s = 1)
    {
        dis[s] = 0;
        for (int i = 0; i < k; i++)
        {
            backup = dis;
            for (int j = 0; j < m; j++)
            {
                int x = ver[j].x, y = ver[j].y, w = ver[j].w;
                dis[y] = std::min(dis[y], backup[x] + w);
            }
        }
    };
    Bellman_ford();
    for (int i = 1; i <= n; i++)
    {
        if (dis[i] > INF / 2)
            std::cout << "INF\n";
        else
            std::cout << dis[i] << '\n';
    }
}