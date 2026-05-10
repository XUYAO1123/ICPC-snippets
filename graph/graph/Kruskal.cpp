struct DSU
{
    std::vector<int> f, sz;
    DSU() {}
    DSU(int n) { init(n); }
    void init(int n)
    {
        f.resize(n);
        std::iota(f.begin(), f.end(), 0);
        sz.assign(n, 1);
    }
    int find(int x)
    {
        while (x != f[x])
        {
            x = f[x] = f[f[x]];
        }
        return x;
    }
    bool same(int x, int y)
    {
        return find(x) == find(y);
    }
    bool merge(int x, int y)
    {
        x = find(x), y = find(y);
        if (x == y)
            return false;
        sz[x] += sz[y];
        f[y] = x;
        return true;
    }
    int size(int x)
    {
        return sz[find(x)];
    }
};
struct Tree
{ // n+1
    using Tint = tuple<int, int, int>;
    int n;
    priority_queue<Tint, vector<Tint>, greater<Tint>> q;
    Tree(int n)
    {
        this->n = n;
    }
    void add(int x, int y, int w)
    {
        q.emplace(w, x, y);
    }
    int kruskal()
    {
        DSU g(n + 1);
        int ans = 0, cnt = 0;
        while (q.size())
        {
            int w, x, y;
            tie(w, x, y) = q.top();
            q.pop();
            if (g.same(x, y))
                continue;
            g.merge(x, y);
            ans += w;
            cnt++;
        }
        if (cnt < n - 1)
            return -1;
        return ans;
    }
};