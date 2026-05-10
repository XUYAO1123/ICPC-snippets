struct HLD
{
    int n, hson;
    vector<int> siz, son;
    vector<int> ans, cnt, color, f;
    std::vector<std::vector<int>> adj;
    HLD(int n) { init(n); }
    void init(int n)
    {
        this->n = n;
        siz.resize(n + 1);
        son.resize(n + 1);
        cnt.resize(n + 1);
        ans.resize(n + 1);
        f.resize(n + 1);
        color.resize(n + 1);
        hson = 0;
        adj.resize(n + 1);
    }
    void add(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    void dfs1(int u, int fa)
    {
        siz[u] = 1;
        for (auto v : adj[u])
        {
            if (v == fa)
                continue;
            dfs1(v, u);
            siz[u] += siz[v];
            if (siz[v] > siz[son[u]])
                son[u] = v;
        }
    }
    void calc(int u, int fa, int val)
    {
        f[cnt[color[u]]]--;
        cnt[color[u]] += val;
        f[cnt[color[u]]]++;
        for (auto v : adj[u])
        {
            if (v == fa || v == hson)
                continue;
            calc(v, u, val);
        }
    }
    void dfs2(int u, int fa, bool opt)
    {
        for (auto v : adj[u])
        {
            if (v == fa || v == son[u])
                continue;
            dfs2(v, u, false);
        }
        if (son[u])
        {
            dfs2(son[u], u, true);
            hson = son[u];
        }
        calc(u, fa, true);
        hson = 0;
        if (f[cnt[color[u]]] * cnt[color[u]] == siz[u])
            ans[u] = 1;
        if (!opt)
        {
            calc(u, fa, -1);
        }
    }
    void update(int u, int fa)
    {
        for (auto v : adj[u])
        {
            if (v == fa)
                continue;
            update(v, u);
            ans[u] += ans[v];
        }
    }
    void work(int root = 1)
    {
        dfs1(root, 0);
        dfs2(root, 0, false);
        update(1, 0);
    }
    int query(int u)
    {
        return ans[u];
    }
};
void solve()
{
    int n;
    std::cin >> n;
    int idx = 0;
    unordered_map<int, int> mp;
    HLD tr(n);
    for (int i = 1; i <= n; i++)
    {
        int p, c;
        std::cin >> c >> p;
        tr.add(i, p);
        if (!mp.count(c))
            mp[c] = ++idx;
        tr.color[i] = mp[c];
    }
    tr.work();
    std::cout << tr.query(1) << '\n';
}