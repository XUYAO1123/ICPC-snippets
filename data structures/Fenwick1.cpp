template <typename T>
struct Fenwick
{
    int n;
    std::vector<T> w;
    Fenwick(int n = 0)
    {
        this->n = n;
        w.assign(n + 1, T());
    }
    void add(int x, T v)
    {
        for (; x <= n; x += x & -x)
            w[x] += v;
    }
    T sum(int x)
    {
        auto ans = T();
        for (; x; x -= x & -x)
            ans += w[x];
        return ans;
    }
    T sum(int l, int r)
    {
        return sum(r) - sum(l - 1);
    }
};