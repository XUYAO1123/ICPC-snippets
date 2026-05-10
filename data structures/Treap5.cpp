using i64 = long long;
struct Treap
{
    struct node
    {
        int l, r;
        int key, pri;
        int sz;
        int tag;
        i64 sum;
    };
    int idx;
    std::vector<node> tr;
    std::vector<int> root;
    std::mt19937 rng;
    Treap(int n)
    {
        root.resize(n + 1);
        tr.resize(n << 6);
        idx = 0;
        root[0] = 0;
        std::random_device rnd;
        rng.seed(rnd());
    }
    int newnode(int x = 0)
    {
        idx++;
        tr[idx].sz = 1;
        tr[idx].tag = 0;
        tr[idx].l = tr[idx].r = 0;
        tr[idx].key = tr[idx].sum = x;
        tr[idx].pri = rng();
        return idx;
    }
    void pushup(int u)
    {
        tr[u].sz = tr[tr[u].l].sz + tr[tr[u].r].sz + 1;
        tr[u].sum = tr[tr[u].l].sum + tr[tr[u].r].sum + tr[u].key;
    }
    int clone(int u)
    {
        int ret = newnode();
        tr[ret] = tr[u];
        return ret;
    }
    void pushdown(int u)
    {
        if (!tr[u].tag)
            return;
        if (tr[u].l != 0)
            tr[u].l = clone(tr[u].l);
        if (tr[u].r != 0)
            tr[u].r = clone(tr[u].r);
        swap(tr[u].l, tr[u].r);
        tr[tr[u].l].tag ^= 1;
        tr[tr[u].r].tag ^= 1;
        tr[u].tag = 0;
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
            l = clone(u);
            split(tr[l].r, x - tr[tr[u].l].sz - 1, tr[l].r, r);
            pushup(l);
        }
        else
        {
            r = clone(u);
            split(tr[r].l, x, l, tr[r].l);
            pushup(r);
        }
    }
    int merge(int l, int r)
    {
        if (l == 0 || r == 0)
            return l + r;
        pushdown(l);
        pushdown(r);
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
    void insert(int now, int lst, int pos, int x)
    {
        int l, r;
        split(root[lst], pos, l, r);
        root[now] = merge(merge(l, newnode(x)), r);
    }
    void del(int now, int lst, int pos)
    {
        int l, r, mid;
        split(root[lst], pos, l, r);
        split(root[lst], pos - 1, l, mid);
        root[now] = merge(l, r);
    }
    void reverse(int now, int lst, int x, int y)
    {
        int l, r, mid;
        split(root[lst], y, l, r);
        split(l, x - 1, l, mid);
        tr[mid].tag ^= 1;
        root[now] = merge(merge(l, mid), r);
    }
    int sum(int now, int lst, int x, int y)
    {
        int l, r, mid;
        split(root[lst], y, l, r);
        split(l, x - 1, l, mid);
        int ret = tr[mid].sum;
        root[now] = merge(merge(l, mid), r);
        return ret;
    }
};
void solve()
{
    int n;
    std::cin >> n;
    Treap tr(n);
    i64 lastans = 0;
    for (int i = 1; i <= n; i++)
    {
        int ver, op;
        std::cin >> ver >> op;
        if (op == 1)
        {
            int p, x;
            std::cin >> p >> x;
            p ^= lastans, x ^= lastans;
            tr.insert(i, ver, p, x);
        }
        else if (op == 2)
        {
            int p;
            std::cin >> p;
            p ^= lastans;
            tr.del(i, ver, p);
        }
        else if (op == 3)
        {
            int x, y;
            std::cin >> x >> y;
            x ^= lastans, y ^= lastans;
            tr.reverse(i, ver, x, y);
        }
        else if (op == 4)
        {
            int x, y;
            std::cin >> x >> y;
            x ^= lastans, y ^= lastans;
            lastans = tr.sum(i, ver, x, y);
            std::cout << lastans << '\n';
        }
    }
}