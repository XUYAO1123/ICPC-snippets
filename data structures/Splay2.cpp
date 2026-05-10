struct Splay
{
    struct node
    {
        int l, r, fa, sz;
        char val;
        int tag = 0;
    };
    int idx, root;
    vector<node> tr;
    Splay(int n)
    {
        idx = 2;
        root = 1;
        tr.resize(n + 3);
        tr[1].sz = 2;
        tr[1].l = 2;
        tr[2].sz = 1;
        tr[2].fa = 1;
    }
    void tagrev(int u)
    {
        swap(tr[u].l, tr[u].r);
        tr[u].tag ^= 1;
    }
    void pushdown(int u)
    {
        if (tr[u].tag)
        {
            tagrev(tr[u].l);
            tagrev(tr[u].r);
            tr[u].tag = 0;
        }
    }
    void pushup(int u)
    {
        tr[u].sz = tr[tr[u].l].sz + tr[tr[u].r].sz + 1;
    }
    int build(int L, int R, int f, string &str)
    {
        if (L > R)
            return 0;
        int mid = L + R >> 1;
        int cur = ++idx;
        tr[cur].fa = f;
        tr[cur].val = str[mid - 1];
        tr[cur].l = build(L, mid - 1, cur, str);
        tr[cur].r = build(mid + 1, R, cur, str);
        pushup(cur);
        return cur;
    }
    int who(int x) { return tr[tr[x].fa].r == x; }
    void rotate(int x)
    {
        int f = tr[x].fa, g = tr[f].fa, son = who(x);
        if (son == 1)
        {
            tr[f].r = tr[x].l;
            if (tr[f].r)
                tr[tr[f].r].fa = f;
            tr[x].l = f;
        }
        else
        {
            tr[f].l = tr[x].r;
            if (tr[f].l)
                tr[tr[f].l].fa = f;
            tr[x].r = f;
        }
        tr[f].fa = x;
        tr[x].fa = g;
        if (g)
        {
            if (tr[g].r == f)
                tr[g].r = x;
            else
                tr[g].l = x;
        }
        pushup(f);
        pushup(x);
    }
    void splay(int x, int goal)
    {
        if (goal == 0)
            root = x;
        while (true)
        {
            int f = tr[x].fa, g = tr[f].fa;
            if (f == goal)
                break;
            if (g != goal)
            {
                if (who(x) == who(f))
                    rotate(f);
                else
                    rotate(x);
            }
            rotate(x);
        }
        pushup(x);
    }
    int kthpos(int k, int u)
    {
        pushdown(u);
        if (k == tr[tr[u].l].sz + 1)
            return u;
        if (k < tr[tr[u].l].sz + 1)
            return kthpos(k, tr[u].l);
        if (k > tr[tr[u].l].sz + 1)
            return kthpos(k - tr[tr[u].l].sz - 1, tr[u].r);
    }
    void insert(int L, string &s)
    {
        int x = kthpos(L, root), y = kthpos(L + 1, root);
        splay(x, 0);
        splay(y, x);
        tr[y].l = build(1, s.size(), y, s);
        pushup(y);
        pushup(x);
    }
    void del(int L, int R)
    { //[L+1,R]
        int x = kthpos(L, root), y = kthpos(R + 1, root);
        splay(x, 0);
        splay(y, x);
        tr[y].l = 0;
        pushup(y);
        pushup(x);
    }
    void inorder(int u)
    {
        if (u == 0)
            return;
        pushdown(u);
        inorder(tr[u].l);
        std::cout << tr[u].val;
        inorder(tr[u].r);
    }
    void get(int pos, int len = 1)
    {
        int x = kthpos(pos, root), y = kthpos(pos + len + 1, root);
        splay(x, 0);
        splay(y, x);
        inorder(tr[y].l);
        std::cout << '\n';
    }
    void reverse(int L, int R)
    { //[L+1,R]
        int x = kthpos(L, root), y = kthpos(R + 1, root);
        splay(x, 0);
        splay(y, x);
        int tmp = tr[tr[x].r].l;
        tagrev(tmp);
    }
};