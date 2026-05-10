struct ScapegoatTree
{
    const double alpha = 0.7;
    struct node
    {
        int l, r, val, tot, sz, del;
        node(int x = 0)
        {
            l = r = 0;
            tot = sz = del = 0;
            val = x;
        }
        void init()
        {
            l = r = 0;
            tot = sz = del = 1;
        }
    };
    vector<node> tr;
    stack<int> stk;
    int root;
    ScapegoatTree(int n)
    {
        root = 0;
        for (int i = n; i >= 1; i--)
            stk.push(i);
        tr.resize(n + 10);
    }
    void pushup(int u)
    {
        tr[u].sz = tr[tr[u].l].sz + tr[tr[u].r].sz + 1;
        tr[u].tot = tr[tr[u].l].tot + tr[tr[u].r].tot + 1;
    }
    void rebuild(int &u)
    {
        vector<int> order;
        std::function<void(int)> inorder = [&](int u)
        {
            if (!u)
                return;
            inorder(tr[u].l);
            if (tr[u].del != 0)
                order.push_back(u);
            else
                stk.push(u);
            inorder(tr[u].r);
        };
        inorder(u);
        std::function<void(int, int, int &)> build = [&](int l, int r, int &u)
        {
            int mid = l + r >> 1;
            u = order[mid - 1];
            if (l == r)
            {
                tr[u].init();
                return;
            }
            if (l < mid)
                build(l, mid - 1, tr[u].l);
            if (l == mid)
                tr[u].l = 0;
            build(mid + 1, r, tr[u].r);
            pushup(u);
        };
        if (order.size())
        {
            build(1, order.size(), u);
        }
        else
        {
            u = 0;
        }
    }
    bool notbalance(int u)
    {
        if ((double)tr[u].sz * alpha <= (double)std::max(tr[tr[u].l].sz, tr[tr[u].r].sz))
        {
            return true;
        }
        else
            return false;
    }
    void insert(int &u, int x)
    {
        if (!u)
        {
            u = stk.top();
            stk.pop();
            tr[u].init();
            tr[u].val = x;
            return;
        }
        tr[u].sz++;
        tr[u].tot++;
        if (tr[u].val >= x)
            insert(tr[u].l, x);
        else
            insert(tr[u].r, x);
        if (notbalance(u))
            rebuild(u);
    }
    void insert(int x)
    {
        insert(root, x);
    }
    int rank(int u, int x)
    {
        if (u == 0)
            return 0;
        if (x > tr[u].val)
            return tr[tr[u].l].sz + tr[u].del + rank(tr[u].r, x);
        return rank(tr[u].l, x);
    }
    int rank(int x)
    {
        return rank(root, x);
    }
    int kth(int k)
    {
        int u = root;
        while (u)
        {
            if (tr[u].del && tr[tr[u].l].sz + 1 == k)
                return tr[u].val;
            else if (tr[tr[u].l].sz >= k)
                u = tr[u].l;
            else
            {
                k -= tr[tr[u].l].sz + tr[u].del;
                u = tr[u].r;
            }
        }
        return tr[u].val;
    }
    void del_k(int &u, int k)
    {
        tr[u].sz--;
        if (tr[u].del && tr[tr[u].l].sz + 1 == k)
        {
            tr[u].del = 0;
            return;
        }
        if (tr[tr[u].l].sz + tr[u].del >= k)
            del_k(tr[u].l, k);
        else
            del_k(tr[u].r, k - tr[tr[u].l].sz - tr[u].del);
    }
    void del(int x)
    {
        del_k(root, rank(root, x) + 1);
        if (tr[root].tot * alpha >= tr[root].sz)
            rebuild(root);
    }
};
void solve()
{
    int q;
    std::cin >> q;
    ScapegoatTree tr(q);
    while (q--)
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
            std::cout << tr.rank(x) + 1 << '\n';
            break;
        case 4:
            std::cout << tr.kth(x) << '\n';
            break;
        case 5:
            std::cout << tr.kth(tr.rank(x)) << '\n';
            break;
        case 6:
            std::cout << tr.kth(tr.rank(x + 1) + 1) << '\n';
            break;
        }
    }
}