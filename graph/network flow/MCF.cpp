template <class T1, class T2>
struct MCF
{
    struct Edge
    {
        int v;
        T1 c;
        T2 f;
        Edge(int v, T1 c, T2 f) : v(v), c(c), f(f) {}
    };
    int n;
    std::vector<Edge> e;
    std::vector<std::vector<int>> g;
    std::vector<T2> h, dis;
    std::vector<int> pre;
    MCF(int n) : n(n), g(n) {}
    void add(int u, int v, T1 c, T2 f)
    {
        if (f < 0)
        {
            g[u].push_back(e.size());
            e.emplace_back(v, 0, f);
            g[v].push_back(e.size());
            e.emplace_back(u, c, -f);
        }
        else
        {
            g[u].push_back(e.size());
            e.emplace_back(v, c, f);
            g[v].push_back(e.size());
            e.emplace_back(u, 0, -f);
        }
    }
    bool dijkstra(int s, int t)
    {
        dis.assign(n, std::numeric_limits<T2>::max());
        pre.assign(n, -1);

        std::priority_queue<std::pair<T2, int>,
                            std::vector<std::pair<T2, int>>,
                            std::greater<std::pair<T2, int>>>
            q;
        dis[s] = 0;
        q.emplace(0, s);
        while (q.size())
        {
            auto [d, u] = q.top();
            q.pop();
            if (dis[u] < d)
                continue;
            for (auto i : g[u])
            {
                auto [v, c, f] = e[i];
                if (c > 0 && dis[v] > d + h[u] - h[v] + f)
                {
                    dis[v] = d + h[u] - h[v] + f;
                    pre[v] = i;
                    q.emplace(dis[v], v);
                }
            }
        }
        return dis[t] != std::numeric_limits<T2>::max();
    }
    std::pair<T1, T2> flow(int s, int t)
    {
        T1 flow = T1();
        T2 cost = T2();
        h.assign(n, T2()); // spfa
        while (dijkstra(s, t))
        {
            for (int i = 0; i < n; i++)
                h[i] += dis[i];
            int aug = std::numeric_limits<T1>::max();
            for (int i = t; i != s; i = e[pre[i] ^ 1].v)
                aug = std::min(aug, e[pre[i]].c);
            for (int i = t; i != s; i = e[pre[i] ^ 1].v)
            {
                e[pre[i]].c -= aug;
                e[pre[i] ^ 1].c += aug;
            }
            flow += aug;
            cost += T2(aug) * h[t];
        }
        return std::make_pair(flow, cost);
    }
};