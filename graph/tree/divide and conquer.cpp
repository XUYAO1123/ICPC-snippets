struct Tree
{
    int n, root;
    vector<vector<PII>> g;
    vector<int> mrem, siz, dist;
    vector<bool> ret, vis;
    Tree(int n)
    {
        this->n = n;
        g.resize(n + 1);
        mrem.resize(n + 1);
        siz.resize(n + 1);
        dist.resize(n + 1);
        vis.assign(n + 1, false);
    }
    void add(int x, int y, int w = 1)
    {
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    vector<int> query;
    void addQ(int x)
    {
        query.push_back(x);
    }
    int sum;
    void calsiz(int u, int fa)
    {
        siz[u] = 1;
        mrem[u] = 0;
        for (auto e : g[u])
        {
            int v, w;
            tie(v, w) = e;
            if (v == fa || vis[v])
                continue;
            calsiz(v, u);
            mrem[u] = std::max(mrem[u], siz[v]);
            siz[u] += siz[v];
        }
        mrem[u] = std::max(mrem[u], sum - siz[u]);
        if (mrem[u] < mrem[root])
            root = u;
    }
    vector<int> dd;
    void caldist(int u, int fa)
    {
        dd.push_back(dist[u]);
        for (auto e : g[u])
        {
            int v, w;
            tie(v, w) = e;
            if (v == fa || vis[v])
                continue;
            dist[v] = dist[u] + w;
            // if(dist[v]>1e7)continue;
            caldist(v, u);
        }
    }
    unordered_map<int, bool> tf;
    queue<int> tag;
    void dfz(int u, int fa)
    {
        tf[0] = true;
        tag.push(0);
        vis[u] = true;
        for (auto e : g[u])
        {
            int v, w;
            tie(v, w) = e;
            if (v == fa || vis[v])
                continue;
            dist[v] = w;
            caldist(v, u);
            for (auto dis : dd)
            {
                // if(dis>1e7)continue;
                for (int i = 0; i < query.size(); i++)
                {
                    if (ret[i])
                        continue;
                    if (query[i] >= dis && tf[query[i] - dis])
                        ret[i] = true;
                }
            }
            for (auto dis : dd)
            {
                // if(dis>1e7)continue;
                tag.push(dis);
                tf[dis] = true;
            }
            dd.clear();
        }
        while (tag.size())
        {
            tf.erase(tag.front());
            tag.pop();
        }
        for (auto e : g[u])
        {
            int v, w;
            tie(v, w) = e;
            if (v == fa || vis[v])
                continue;
            sum = siz[v];
            root = 0;
            mrem[root] = numeric_limits<int>::max();
            calsiz(v, u);
            calsiz(root, 0);
            dfz(root, u);
        }
    }
    void work()
    {
        ret.assign(query.size(), false);
        root = 0;
        mrem[root] = numeric_limits<int>::max();
        sum = n;
        calsiz(1, 0);
        calsiz(root, 0);
        dfz(root, 0);
        for (auto ok : ret)
        {
            if (ok)
                std::cout << "AYE\n";
            else
                std::cout << "NAY\n";
        }
    }
};
void solve()
{
    int n, m;
    std::cin >> n >> m;
    Tree tr(n);
    for (int i = 1; i < n; i++)
    {
        int u, v, w;
        std::cin >> u >> v >> w;
        tr.add(u, v, w);
    }
    while (m--)
    {
        int k;
        std::cin >> k;
        tr.addQ(k);
    }
    tr.work();
}