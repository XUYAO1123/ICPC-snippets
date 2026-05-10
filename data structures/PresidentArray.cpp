struct PresidentTree
{
    int n, tot;
    struct node
    {
        int l, r;
        int val = 0;
    };
    std::vector<int> root;
    std::vector<node> tr;
    PresidentTree(std::vector<int> &a, int m)
    {
        this->n = a.size();
        tot = 0;
        root.resize(m + 1);
        tr.resize(n << 5); // 2n-1+m(ceil(__lg(n))+1)
        std::function<int(int, int)> build = [&](int l, int r)
        {
            int root = ++tot;
            if (r == l)
            {
                tr[root].val = a[l - 1];
                return root;
            }
            int m = l + r >> 1;
            tr[root].l = build(l, m);
            tr[root].r = build(m + 1, r);
            return root;
        };
        root[0] = build(1, n);
    }

    int update(int p, int l, int r, int pos, int val)
    {
        int dir = ++tot;
        tr[dir] = tr[p];
        if (l == r)
        {
            tr[dir].val = val;
            return dir;
        }
        int m = l + r >> 1;
        if (pos <= m)
            tr[dir].l = update(tr[dir].l, l, m, pos, val);
        else
            tr[dir].r = update(tr[dir].r, m + 1, r, pos, val);
        return dir;
    }

    void update(int nver, int ver, int pos, int val)
    {
        root[nver] = update(root[ver], 1, n, pos, val);
    }
    int query(int p, int l, int r, int k)
    {
        if (l == r)
            return tr[p].val;
        int m = l + r >> 1;
        if (k <= m)
            return query(tr[p].l, l, m, k);
        else
            return query(tr[p].r, m + 1, r, k);
    }
    int query(int nver, int ver, int k)
    {
        root[nver] = root[ver];
        return query(root[ver], 1, n, k);
    }
};