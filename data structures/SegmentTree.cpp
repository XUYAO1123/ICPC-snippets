template <class Info>
struct SegmentTree
{
    int n;
    std::vector<Info> info;
    SegmentTree() : n(0) {}
    SegmentTree(int n_, Info v_ = Info()) { init(n_, v_); }
    template <class T>
    SegmentTree(std::vector<T> &v) { init(v); }
    void init(int n_, Info v_ = Info()) { init(std::vector(n_, v_)); }
    template <class T>
    void init(std::vector<T> init_)
    {
        n = init_.size();
        info.assign(4 << std::__lg(n), Info());
        std::function<void(int, int, int)> build = [&](int p, int l, int r)
        {
            if (r - l == 1)
            {
                info[p] = init_[l];
                return;
            }
            int m = l + r >> 1;
            build(p << 1, l, m);
            build(p << 1 | 1, m, r);
            pushup(p);
        };
        build(1, 0, n); //[0,n)
    }
    void pushup(int p)
    {
        info[p] = info[p << 1] + info[p << 1 | 1];
    }
    void modify(int p, int l, int r, int pos, const Info &v)
    {
        if (r - l == 1)
        {
            info[p] = v;
            return;
        }
        int m = l + r >> 1;
        if (pos < m)
            modify(p << 1, l, m, pos, v);
        else
            modify(p << 1 | 1, m, r, pos, v);
        pushup(p);
    }
    void modify(int pos, const Info &v)
    {
        modify(1, 0, n, pos, v);
    }

    Info query(int p, int l, int r, int x, int y)
    {
        if (l >= y || r <= x)
            return Info();
        if (l >= x && r <= y)
            return info[p];
        int m = l + r >> 1;
        return query(p << 1, l, m, x, y) + query(p << 1 | 1, m, r, x, y);
    }
    Info query(int l, int r)
    {
        return query(1, 0, n, l, r);
    }
    template <class F>
    int findFirst(int p, int l, int r, int x, int y, F pred)
    {
        if (l >= y || r <= x || !pred(info[p]))
            return -1;
        if (r - l == 1)
            return l;
        int m = l + r >> 1;
        int res = findFirst(p << 1, l, m, x, y, pred);
        if (res == -1)
            res = findFirst(p << 1 | 1, m, r, x, y, pred);
        return res;
    }
    template <class F>
    int findFirst(int l, int r, F pred)
    {
        return findFirst(1, 0, n, l, r, pred);
    }
    template <class F>
    int findLast(int p, int l, int r, int x, int y, F pred)
    {
        if (l >= y || r <= x || !pred(info[p]))
            return -1;
        if (r - l == 1)
            return l;
        int m = l + r >> 1;
        int res = findLast(p << 1 | 1, m, r, x, y, pred);
        if (res == -1)
            res = findLast(p << 1, l, m, x, y, pred);
        return res;
    }
    template <class F>
    int findLast(int l, int r, F pred)
    {
        return findLast(1, 0, n, l, r, pred);
    }
};
struct Info
{
    int val;
    Info(int x = 0) { val = x; }
};
Info operator+(Info a, Info b)
{
    Info ans(std::max(a.val, b.val));
    return ans;
}