struct PersistentDSU
{
    int n, tot;
    std::vector<int> root;
    struct node
    {
        int l, r;
        int val, rnk = 1;
    };
    std::vector<node> tr;
    PersistentDSU(int n, int m)
    {
        this->n = n;
        tot = 0;
        root.resize(m + 1);
        tr.resize((n + 1) * 2 + (m + 1) * 40); // 2n-1+2*m(ceil(__lg(n))+1)
        std::function<int(int, int)> build = [&](int l, int r)
        {
            int root = ++tot;
            if (r == l)
            {
                tr[root].val = l;
                tr[root].rnk = 1;
                return root;
            }
            int m = l + r >> 1;
            tr[root].l = build(l, m);
            tr[root].r = build(m + 1, r);
            return root;
        };
        root[0] = build(1, n);
    }
    int getrnk(int p, int l, int r, int pos)
    {
        if (l == r)
            return tr[p].rnk;
        int m = l + r >> 1;
        if (pos <= m)
            return getrnk(tr[p].l, l, m, pos);
        else
            return getrnk(tr[p].r, m + 1, r, pos);
    }
    int getrnk(int ver, int pos)
    {
        return getrnk(root[ver], 1, n, pos);
    }
    int modifyrnk(int now, int l, int r, int pos, int val)
    {
        int rt = ++tot;
        tr[rt] = tr[now];
        if (l == r)
        {
            tr[rt].rnk = std::max(tr[rt].rnk, val);
            return rt;
        }
        int m = l + r >> 1;
        if (pos <= m)
        {
            tr[rt].l = modifyrnk(tr[now].l, l, m, pos, val);
        }
        else
        {
            tr[rt].r = modifyrnk(tr[now].r, m + 1, r, pos, val);
        }
        return rt;
    }
    int modifyrnk(int now, int pos, int val)
    {
        return modifyrnk(now, 1, n, pos, val);
    }
    int query(int p, int l, int r, int pos)
    {
        if (l == r)
            return tr[p].val;
        int m = l + r >> 1;
        if (pos <= m)
        {
            return query(tr[p].l, l, m, pos);
        }
        else
        {
            return query(tr[p].r, m + 1, r, pos);
        }
    }
    int findroot(int p, int pos)
    {
        int f = query(p, 1, n, pos);
        if (pos == f)
            return pos;
        return findroot(p, f);
    }
    int modify(int now, int l, int r, int pos, int fa)
    {
        int rt = ++tot;
        tr[rt] = tr[now];
        if (l == r)
        {
            tr[rt].val = fa;
            return rt;
        }
        int m = l + r >> 1;
        if (pos <= m)
        {
            tr[rt].l = modify(tr[now].l, l, m, pos, fa);
        }
        else
        {
            tr[rt].r = modify(tr[now].r, m + 1, r, pos, fa);
        }
        return rt;
    }
    int modify(int ver, int pos, int fa)
    {
        return modify(root[ver], 1, n, pos, fa);
    }
    void merge(int ver, int a, int b)
    {
        int fa = findroot(root[ver - 1], a), fb = findroot(root[ver - 1], b);
        if (fa != fb)
        {
            if (getrnk(ver - 1, fa) > getrnk(ver - 1, fb))
                std::swap(fa, fb);
            int tmp = modify(ver - 1, fa, fb);
            root[ver] = modifyrnk(tmp, fb, getrnk(ver - 1, fa) + 1);
        }
        else
        {
            root[ver] = root[ver - 1];
        }
    }
    void rollback(int now, int aim)
    {
        root[now] = root[aim];
    }
    bool same(int ver, int a, int b)
    {
        root[ver] = root[ver - 1];
        if (findroot(root[ver], a) == findroot(root[ver], b))
        {
            return true;
        }
        else
            return false;
    }
};