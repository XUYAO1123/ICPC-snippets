struct PresidentTree
{
    int n, tot;
    struct node
    {
        int l, r;
        int sum = 0;
    };
    std::vector<int> root;
    std::vector<node> tr;
    PresidentTree(int n)
    {
        this->n = n;
        tot = 0;
        root.resize(n + 10);
        tr.resize(n << 5); // 2n-1+n(ceil(__lg(n))+1)
        std::function<int(int, int)> build = [&](int l, int r)
        {
            int root = ++tot;
            if (r == l)
                return root;
            int m = l + r >> 1;
            tr[root].l = build(l, m);
            tr[root].r = build(m + 1, r);
            return root;
        };
        root[0] = build(1, n);
    }
    void insert(int pos, int id)
    {
        root[pos] = update(id, 1, n, root[pos - 1]);
    }
    int update(int k, int l, int r, int rt)
    {
        int dir = ++tot;
        tr[dir].l = tr[rt].l;
        tr[dir].r = tr[rt].r;
        tr[dir].sum = tr[rt].sum + 1;
        if (l == r)
            return dir;
        int m = l + r >> 1;
        if (k <= m)
            tr[dir].l = update(k, l, m, tr[dir].l);
        else
            tr[dir].r = update(k, m + 1, r, tr[dir].r);
        return dir;
    }
    //(v1,v2]
    int query(int v1, int v2, int l, int r, int k)
    {
        int m = l + r >> 1;
        int cnt = tr[tr[v2].l].sum - tr[tr[v1].l].sum;
        if (l == r)
            return l;
        if (k <= cnt)
            return query(tr[v1].l, tr[v2].l, l, m, k);
        else
            return query(tr[v1].r, tr[v2].r, m + 1, r, k - cnt);
    }
    //[v1,v2]
    int query(int l, int r, int k)
    {
        return query(root[l - 1], root[r], 1, n, k);
    }
};