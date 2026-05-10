struct LCT
{
    struct node
    {
        int fa, sum, val;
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
    void pushup(int x)
    {
        tr[x].sum = tr[x].val ^ tr[tr[x].ch[0]].sum ^ tr[tr[x].ch[1]].sum;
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
        pushup(p);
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
        pushup(x);
    }
    void access(int x)
    {
        for (int child = 0; x; child = x, x = tr[x].fa)
        {
            splay(x);
            tr[x].ch[1] = child;
            pushup(x);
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
        pushup(y);
    }

    void setval(int id, int val)
    {
        tr[id].val = val;
        tr[id].sum = tr[id].val;
    }
    int query(int x, int y)
    {
        split(x, y);
        return tr[y].sum;
    }
    void modify(int id, int b)
    {
        splay(id);
        tr[id].val = b;
    }
};
void solve()
{
    int n, m;
    std::cin >> n >> m;
    LCT tr(n);
    for (int i = 1; i <= n; i++)
    {
        int x;
        std::cin >> x;
        tr.setval(i, x);
    }
    while (m--)
    {
        int op, a, b;
        std::cin >> op >> a >> b;
        if (op == 0)
        {
            std::cout << tr.query(a, b) << '\n';
        }
        else if (op == 1)
        {
            tr.link(a, b);
        }
        else if (op == 2)
        {
            tr.cut(a, b);
        }
        else if (op == 3)
        {
            tr.modify(a, b);
        }
    }
}