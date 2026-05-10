struct Treap
{
    struct node
    {
        int l, r;
        int key, pri;
        int sz;
    };
    int idx, root;
    std::vector<node> tr;
    std::mt19937 rng;
    Treap(int n)
    {
        tr.resize(n + 1);
        idx = 0;
        root = 0;
        std::random_device rd;
        rng.seed(rd());
    }
    int newnode(int x)
    {
        idx++;
        tr[idx].sz = 1;
        tr[idx].l = tr[idx].r = 0;
        tr[idx].key = x;
        tr[idx].pri = rng();
        return idx;
    }
    void pushup(int u)
    {
        tr[u].sz = tr[tr[u].l].sz + tr[tr[u].r].sz + 1;
    }
    void split(int u, int x, int &l, int &r)
    {
        if (u == 0)
        {
            l = 0;
            r = 0;
            return;
        }
        if (tr[u].key <= x)
        {
            l = u;
            split(tr[u].r, x, tr[u].r, r);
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
            tr[l].r = merge(tr[l].r, r);
            pushup(l);
            return l;
        }
        else
        {
            tr[r].l = merge(l, tr[r].l);
            pushup(r);
            return r;
        }
    }
    void insert(int x)
    {
        int l, r;
        split(root, x, l, r);
        root = merge(merge(l, newnode(x)), r);
    }
    void del(int x)
    {
        int l, mid, r;
        split(root, x, l, r);
        split(l, x - 1, l, mid);
        mid = merge(tr[mid].l, tr[mid].r);
        root = merge(merge(l, mid), r);
    }
    int rank(int x)
    {
        int l, r;
        split(root, x - 1, l, r);
        int ret = tr[l].sz + 1;
        root = merge(l, r);
        return ret;
    }
    int kth(int u, int k)
    {
        if (k == tr[tr[u].l].sz + 1)
            return tr[u].key;
        else if (k <= tr[tr[u].l].sz + 1)
        {
            return kth(tr[u].l, k);
        }
        else
        {
            return kth(tr[u].r, k - tr[tr[u].l].sz - 1);
        }
    }
    int kth(int k) { return kth(root, k); }
    int pre(int x)
    {
        int l, r;
        split(root, x - 1, l, r);
        int ret = kth(l, tr[l].sz);
        root = merge(l, r);
        return ret;
    }
    int suc(int x)
    {
        int l, r;
        split(root, x, l, r);
        int ret = kth(r, 1);
        root = merge(l, r);
        return ret;
    }
};
void solve()
{
    int n;
    std::cin >> n;
    Treap tr(n);
    while (n--)
    {
        int op, x;
        std::cin >> op >> x;
        switch (op)
        {
        case 1:
            tr.insert(x);
            break;
        case 2:
            tr.del(x);
            break;
        case 3:
            std::cout << tr.rank(x) << '\n';
            break;
        case 4:
            std::cout << tr.kth(x) << '\n';
            break;
        case 5:
            std::cout << tr.pre(x) << '\n';
            break;
        case 6:
            std::cout << tr.suc(x) << '\n';
            break;
        }
    }
}