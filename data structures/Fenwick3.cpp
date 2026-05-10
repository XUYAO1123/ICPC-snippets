template <typename T>
struct Fenwick
{
    int n;
    std::vector<T> w, base;
    Fenwick(int n = 0)
    {
        this->n = n;
        w.assign(n + 1, T());
        base.assign(n + 1, T());
    }
    void add(int x, T v)
    {
        base[x] = v;
        for (; x <= n; x += x & -x)
        {
            w[x] = base[x];
            for (int i = 1; i < (x & -x); i <<= 1)
            {
                w[x] = std::max(w[x], w[x - i]);
            }
        }
    }
    T getmax(int l, int r)
    {
        T ans = T();
        while (r >= l)
        {
            ans = std::max(ans, base[r]);
            for (r--; r - (r & -r) >= l; r -= r & -r)
                ans = std::max(ans, w[r]);
        }
        return ans;
    }
};