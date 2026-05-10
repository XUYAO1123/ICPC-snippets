struct Treap
{
    struct node
    {
        int l, r;
        int key, pri;
        int sz;
    };
    int idx;
    std::vector<int> root;
    std::vector<node> tr;
    std::mt19937 rng;
    Treap(int n)
    {
        tr.resize((n + 1) * 50);
        root.resize(n + 1);
        root[0] = 0;
        idx = 0;
        std::random_device rnd;
        rng.seed(rnd());
    }
    int newnode(int x = 0)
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
        int newu = newnode();
        tr[newu] = tr[u];
        if (tr[u].key <= x)
        {
            l = newu;
            split(tr[newu].r, x, tr[newu].r, r);
        }
        else
        {
            r = newu;
            split(tr[newu].l, x, l, tr[newu].l);
        }
        pushup(newu);
    }
    int merge(int l, int r)
    {
        if (l == 0 || r == 0)
            return l + r;
        if (tr[l].pri > tr[r].pri)
        {
            int newrt = newnode();
            tr[newrt] = tr[l];
            tr[newrt].r = merge(tr[newrt].r, r);
            pushup(newrt);
            return newrt;
        }
        else
        {
            int newrt = newnode();
            tr[newrt] = tr[r];
            tr[newrt].l = merge(l, tr[newrt].l);
            pushup(newrt);
            return newrt;
        }
    }
    void insert(int now, int lst, int val)
    {
        root[now] = root[lst];
        int l, r;
        split(root[now], val, l, r);
        root[now] = merge(merge(l, newnode(val)), r);
    }
    void del(int now, int lst, int val)
    {
        root[now] = root[lst];
        int l, mid, r;
        split(root[now], val, l, r);
        split(l, val - 1, l, mid);
        mid = merge(tr[mid].l, tr[mid].r);
        root[now] = merge(merge(l, mid), r);
    }

    int rank(int now, int lst, int val)
    {
        root[now] = root[lst];
        int l, r;
        split(root[now], val - 1, l, r);
        int ret = tr[l].sz + 1;
        root[now] = merge(l, r);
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
    int kth(int now, int lst, int k)
    {
        root[now] = root[lst];
        return kth(root[now], k);
    }
    int pre(int now, int lst, int val)
    {
        root[now] = root[lst];
        int l, r;
        split(root[now], val - 1, l, r);
        int ret;
        if (l == 0)
        {
            ret = -2147483647;
        }
        else
            ret = kth(l, tr[l].sz);
        root[now] = merge(l, r);
        return ret;
    }
    int suc(int now, int lst, int val)
    {
        root[now] = root[lst];
        int l, r;
        split(root[now], val, l, r);
        int ret;
        if (r == 0)
        {
            ret = 2147483647;
        }
        else
            ret = kth(r, 1);
        root[now] = merge(l, r);
        return ret;
    }
};
void solve()
{
    int n;
    std::cin >> n;
    Treap tr(n);
    for (int i = 1; i <= n; i++)
    {
        int v, op, x;
        std::cin >> v >> op >> x;
        switch (op)
        {
        case 1:
            tr.insert(i, v, x);
            break;
        case 2:
            tr.del(i, v, x);
            break;
        case 3:
            std::cout << tr.rank(i, v, x) << '\n';
            break;
        case 4:
            std::cout << tr.kth(i, v, x) << '\n';
            break;
        case 5:
            std::cout << tr.pre(i, v, x) << '\n';
            break;
        case 6:
            std::cout << tr.suc(i, v, x) << '\n';
            break;
        }
    }
}