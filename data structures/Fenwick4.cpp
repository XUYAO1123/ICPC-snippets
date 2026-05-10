template <typename T>
struct Fenwick2D
{
    int n, m;
    std::vector<std::vector<T>> w;
    Fenwick2D(int n, int m)
    {
        this->n = n;
        this->m = m;
        w.assign(n + 1, std::vector<int>(m + 1, T()));
    }
    void add(int x, int y, int k)
    {
        for (int i = x; i <= n; i += i & -i)
        {
            for (int j = y; j <= m; j += j & -j)
                w[i][j] += k;
        }
    }
    void add(int a1, int b1, int a2, int b2, int k)
    {
        a2++, b2++;
        add(a1, b1, k);
        add(a2, b2, k);
        add(a1, b2, -k);
        add(a2, b1, -k);
    }
    T ask(int x, int y)
    {
        T ans = T();
        for (int i = x; i; i -= i & -i)
        {
            for (int j = y; j; j -= j & -j)
                ans += w[i][j];
        }
        return ans;
    }
    T ask(int a1, int b1, int a2, int b2)
    {
        a1--, b1--;
        return ask(a2, b2) - ask(a1, b2) - ask(a2, b1) + ask(a1, b1);
    }
};