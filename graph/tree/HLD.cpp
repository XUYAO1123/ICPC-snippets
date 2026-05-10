struct HLD
{
    int n, cur;
    vector<int> siz, parent, dep, top;
    vector<int> in, out, seq;
    std::vector<std::vector<int>> adj;
    LazySegmentTree<Info, Tag> tr;
    HLD(int n) { init(n); }
    void init(int n)
    {
        this->n = n;
        siz.resize(n + 1);
        parent.resize(n + 1);
        dep.resize(n + 1);
        top.resize(n + 1);
        in.resize(n + 1);
        out.resize(n + 1);
        seq.resize(n + 1);
        cur = 0;
        adj.resize(n + 1);
    }
    void add(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    void dfs1(int u)
    {
        if (parent[u] != -1)
        {
            adj[u].erase(std::find(adj[u].begin(), adj[u].end(), parent[u]));
        }
        siz[u] = 1;
        for (auto &v : adj[u])
        {
            parent[v] = u;
            dep[v] = dep[u] + 1;
            dfs1(v);
            siz[u] += siz[v];
            if (siz[v] > siz[adj[u][0]])
                swap(v, adj[u][0]);
        }
    }
    void dfs2(int u)
    {
        in[u] = cur++;
        seq[in[u]] = u;
        for (auto v : adj[u])
        {
            top[v] = (v == adj[u][0] ? top[u] : v);
            dfs2(v);
        }
        out[u] = cur;
    }
    int lca(int u, int v)
    {
        while (top[u] != top[v])
        {
            if (dep[top[u]] > dep[top[v]])
            {
                u = parent[top[u]];
            }
            else
            {
                v = parent[top[v]];
            }
        }
        return dep[u] < dep[v] ? u : v;
    }
    void work(int root = 1)
    {
        top[root] = root;
        dep[root] = 0;
        parent[root] = -1;
        dfs1(root);
        dfs2(root);
    }
    void build(vector<int> a)
    {
        tr.init(vector<Info>(a.size()));
        for (int i = 0; i < n; i++)
        {
            tr.modify(in[i + 1], a[i]);
        }
    }
    int query(int x, int y)
    {
        int ans = 0;
        while (top[x] != top[y])
        {
            if (dep[top[x]] < dep[top[y]])
                swap(x, y);
            ans = (ans + tr.query(in[top[x]], in[x] + 1).val) % mod;
            x = parent[top[x]];
        }
        if (dep[x] > dep[y])
            swap(x, y);
        ans = (ans + tr.query(in[x], in[y] + 1).val) % mod;
        return ans;
    }
    int query(int x)
    {
        int ans = tr.query(in[x], in[x] + siz[x]).val % mod;
        return ans;
    }
    void modify(int x, int y, Tag z)
    {
        while (top[x] != top[y])
        {
            if (dep[top[x]] < dep[top[y]])
                swap(x, y);
            tr.modify(in[top[x]], in[x] + 1, z);
            x = parent[top[x]];
        }
        if (dep[x] > dep[y])
            swap(x, y);
        tr.modify(in[x], in[y] + 1, z);
    }
    void modify(int x, Tag z)
    {
        tr.modify(in[x], in[x] + siz[x], z);
    }
};
void solve()
{
    int n, m, r;
    std::cin >> n >> m >> r >> mod;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        std::cin >> a[i], a[i] %= mod;
    HLD hld(n);
    for (int i = 1; i < n; i++)
    {
        int u, v;
        std::cin >> u >> v;
        hld.add(u, v);
    }
    hld.work(r);
    hld.build(a);
    while (m--)
    {
        int op;
        std::cin >> op;
        if (op == 1)
        {
            int x, y, z;
            std::cin >> x >> y >> z;
            hld.modify(x, y, Tag(z));
        }
        else if (op == 2)
        {
            int x, y;
            std::cin >> x >> y;
            std::cout << hld.query(x, y) << '\n';
        }
        else if (op == 3)
        {
            int x, z;
            std::cin >> x >> z;
            hld.modify(x, Tag(z));
        }
        else if (op == 4)
        {
            int x;
            std::cin >> x;
            std::cout << hld.query(x) << '\n';
        }
    }
}