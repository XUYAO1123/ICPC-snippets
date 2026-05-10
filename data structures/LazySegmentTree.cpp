template <class Info, class Tag>
struct LazySegmentTree
{
    int n;
    std::vector<Info> info;
    std::vector<Tag> tag;
    LazySegmentTree() {}
    LazySegmentTree(int n) { init(vector<Info>(4 << std::__lg(n))); }
    LazySegmentTree(std::vector<Info> &_init)
    {
        init(_init);
    }
    void init(std::vector<Info> _init)
    {
        this->n = _init.size();
        info.resize(4 << std::__lg(_init.size()));
        tag.resize(4 << std::__lg(_init.size()));
        std::function<void(int, int, int)> build = [&](int p, int l, int r)
        {
            if (r - l == 1)
            {
                info[p] = _init[l];
                return;
            }
            int m = l + r >> 1;
            build(p << 1, l, m);
            build(p << 1 | 1, m, r);
            pushup(p);
        };
        build(1, 0, n);
    }
    void pushup(int p)
    {
        info[p] = info[p << 1] + info[p << 1 | 1];
    }
    void apply(int p, const Tag &v)
    {
        info[p].apply(v);
        tag[p].apply(v);
    }
    void pushdown(int p)
    {
        apply(p << 1, tag[p]);
        apply(p << 1 | 1, tag[p]);
        tag[p] = Tag();
    }
    void modify(int p, int l, int r, int pos, const Info &v)
    {
        if (r - l == 1)
        {
            info[p] = v;
            return;
        }
        pushdown(p);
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
        pushdown(p);
        return query(p << 1, l, m, x, y) + query(p << 1 | 1, m, r, x, y);
    }
    Info query(int l, int r)
    {
        return query(1, 0, n, l, r);
    }

    void modify(int p, int l, int r, int x, int y, const Tag &v)
    {
        if (l >= y || r <= x)
            return;
        if (l >= x && r <= y)
        {
            apply(p, v);
            return;
        }
        int m = l + r >> 1;
        pushdown(p);
        modify(p << 1, l, m, x, y, v);
        modify(p << 1 | 1, m, r, x, y, v);
        pushup(p);
    }
    void modify(int l, int r, const Tag &v)
    {
        return modify(1, 0, n, l, r, v);
    }
};

struct Tag
{
    int add;
    Tag(int x = 0) { this->add = x; }
    void apply(const Tag &t) { add += t.add; }
};
struct Info
{
    int val, len;
    Info(int x = 0, int y = 1)
    {
        this->val = x;
        this->len = y;
    }
    void apply(const Tag &t)
    {
        val += t.add * len;
    }
};
Info operator+(Info a, Info b)
{
    return Info(a.val + b.val, a.len + b.len);
}

struct Tag
{
    int add, mul;
    Tag(int x = 0, int y = 1)
    {
        this->add = x;
        this->mul = y;
    }
    void apply(const Tag &t)
    {
        add = (add * t.mul % mod + t.add) % mod;
        mul = (mul * t.mul) % mod;
    }
};
struct Info
{
    int val, len;
    Info(int x = 0, int y = 1)
    {
        this->val = x;
        this->len = y;
    }
    void apply(const Tag &t)
    {
        val = ((val * t.mul) % mod + len * t.add % mod) % mod;
    }
};
Info operator+(Info a, Info b)
{
    return Info((a.val + b.val) % mod, a.len + b.len);
}

struct Tag
{
    int tag;
    Tag(int x = 0) { this->tag = x; }
    void apply(const Tag &t) { tag ^= t.tag; }
};
struct Info
{
    int l, r;
    std::array<int, 20> w;
    Info(int x = 0, int y = 0, int z = 1)
    {
        l = y, r = z;
        for (int i = 0; i < 20; i++)
        {
            w[i] = (x >> i & 1);
        }
    }
    void apply(const Tag &t)
    {
        for (int i = 0; i < 20; i++)
        {
            if (t.tag >> i & 1)
            {
                w[i] = r - l - w[i];
            }
        }
    }
};
Info operator+(Info a, Info b)
{
    Info ans(0, a.l, b.r);
    for (int i = 0; i < 20; i++)
    {
        ans.w[i] = a.w[i] + b.w[i];
    }
    return ans;
}