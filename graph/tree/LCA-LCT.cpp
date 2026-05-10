struct LCT
{
    struct node
    {
        int fa;
        int tag;
        int ch[2];
    };
    vector<node> tr;
    LCT(int n)
    {
        tr.resize(n + 1);
    }
    bool isRoot(int x)
    {
        int parent = tr[x].fa;
        return tr[parent].ch[0] != x && tr[parent].ch[1] != x;
    }
    void reverse(int x)
    {
        if (!x)
            return;
        std::swap(tr[x].ch[0], tr[x].ch[1]);
        tr[x].tag ^= 1;
    }
    void pushdown(int x)
    {
        if (tr[x].tag)
        {
            reverse(tr[x].ch[0]);
            reverse(tr[x].ch[1]);
            tr[x].tag = 0;
        }
    }
    void push(int x)
    {
        if (!isRoot(x))
            push(tr[x].fa);
        pushdown(x);
    }
    void rotate(int x)
    {
        int p = tr[x].fa, g = tr[p].fa;
        int who = (tr[p].ch[1] == x);
        if (!isRoot(p))
        {
            tr[g].ch[(tr[g].ch[1] == p)] = x;
        }
        tr[x].fa = g;
        tr[p].ch[who] = tr[x].ch[who ^ 1];
        if (tr[x].ch[who ^ 1])
            tr[tr[x].ch[who ^ 1]].fa = p;
        tr[p].fa = x;
        tr[x].ch[who ^ 1] = p;
    }
    void splay(int x)
    {
        push(x);
        while (!isRoot(x))
        {
            int p = tr[x].fa, g = tr[p].fa;
            if (!isRoot(p))
            {
                (tr[g].ch[0] == p) ^ (tr[p].ch[0] == x) ? rotate(x) : rotate(p);
            }
            rotate(x);
        }
    }
    void access(int x)
    {
        for (int child = 0; x; child = x, x = tr[x].fa)
        {
            splay(x);
            tr[x].ch[1] = child;
        }
    }
    void makeroot(int x)
    {
        access(x);
        splay(x);
        reverse(x);
    }
    void split(int x, int y)
    {
        makeroot(x);
        access(y);
        splay(y);
    }
    int findroot(int x)
    {
        access(x);
        splay(x);
        while (tr[x].ch[0])
        {
            pushdown(x);
            x = tr[x].ch[0];
        }
        return x;
    }
    void link(int x, int y)
    {
        if (findroot(x) == findroot(y))
            return;
        makeroot(x);
        tr[x].fa = y;
    }
    void cut(int x, int y)
    {
        split(x, y);
        if (tr[y].ch[0] != x || tr[x].ch[1])
            return;
        tr[x].fa = tr[y].ch[0] = 0;
    }
    int lca(int x, int y)
    {
        access(x);
        int ans;
        for (int child = 0; y; child = y, y = tr[y].fa)
        {
            splay(y);
            tr[y].ch[1] = child;
            ans = y;
        }
        return ans;
    }
};
void solve()
{
    int n, m, s;
    std::cin >> n >> m >> s;
    LCT tr(n);
    for (int i = 1; i < n; i++)
    {
        int u, v;
        std::cin >> u >> v;
        tr.link(u, v);
    }
    tr.makeroot(s);
    while (m--)
    {
        int x, y;
        std::cin >> x >> y;
        std::cout << tr.lca(x, y) << '\n';
    }
}