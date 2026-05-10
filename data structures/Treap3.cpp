struct Treap
{
    struct node
    {
        int l, r;
        int key, pri;
        int sz;
        int tag;
    };
    int idx, root;
    std::vector<node> tr;
    std::mt19937 rng;
    Treap(int n)
    {
        tr.resize(n + 1);
        idx = 0;
        root = 0;
        build(n);
        std::random_device rnd;
        rng.seed(rnd());
    }
    void build(int n)
    {
        for (int i = 1; i <= n; i++)
        {
            root = merge(root, newnode(i));
        }
    }
    int newnode(int x)
    {
        idx++;
        tr[idx].sz = 1;
        tr[idx].tag = 0;
        tr[idx].l = tr[idx].r = 0;
        tr[idx].key = x;
        tr[idx].pri = rng();
        return idx;
    }
    void pushup(int u)
    {
        tr[u].sz = tr[tr[u].l].sz + tr[tr[u].r].sz + 1;
    }
    void pushdown(int u)
    {
        if (tr[u].tag)
        {
            swap(tr[u].l, tr[u].r);
            tr[tr[u].l].tag ^= 1;
            tr[tr[u].r].tag ^= 1;
            tr[u].tag = 0;
        }
    }
    void split(int u, int x, int &l, int &r)
    {
        if (u == 0)
        {
            l = 0;
            r = 0;
            return;
        }
        pushdown(u);
        if (tr[tr[u].l].sz + 1 <= x)
        {
            l = u;
            split(tr[u].r, x - tr[tr[u].l].sz - 1, tr[u].r, r);
        }
        else
        {
            r = u;
            split(tr[u].l, x, l, tr[u].l);
        }
        pushup(u);
    }
    int merge(int l, int r)
    {
        if (l == 0 || r == 0)
            return l + r;
        if (tr[l].pri > tr[r].pri)
        {
            pushdown(l);
            tr[l].r = merge(tr[l].r, r);
            pushup(l);
            return l;
        }
        else
        {
            pushdown(r);
            tr[r].l = merge(l, tr[r].l);
            pushup(r);
            return r;
        }
    }
    void inorder(int u)
    {
        if (u == 0)
            return;
        pushdown(u);
        inorder(tr[u].l);
        std::cout << tr[u].key << ' ';
        inorder(tr[u].r);
    }
    void reverse(int x, int y)
    {
        int l, r, mid;
        split(root, y, l, r);
        split(l, x - 1, l, mid);
        tr[mid].tag ^= 1;
        root = merge(merge(l, mid), r);
    }
};
void solve()
{
    int n, m;
    std::cin >> n >> m;
    Treap tr(n);
    while (m--)
    {
        int l, r;
        std::cin >> l >> r;
        tr.reverse(l, r);
    }
    tr.inorder(tr.root);
    std::cout << '\n';
}