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
    int kth(int rank)
    {
        int ans = 0;
        for (int i = 1 << std::__lg(n); i; i >>= 1)
        {
            if (ans + i < n && w[ans + i] < rank)
            {
                rank -= w[ans + i];
                ans += i;
            }
        }
        return ans + 1;
    }
    int rank(T x)
    {
        int ans = 1;
        for (x--; x; x -= x & -x)
            ans += w[x];
        return ans;
    }
    int pre(T x) { return kth(rank(x) - 1); };
    int suc(T x) { return kth(rank(x + 1)); }
};