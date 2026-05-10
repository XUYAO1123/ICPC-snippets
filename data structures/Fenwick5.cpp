template <typename T>
struct Fenwick2D
{
    int n, m;
    std::vector<std::vector<T>> w1, w2, w3, w4;
    Fenwick2D(int n, int m)
    {
        this->n = n;
        this->m = m;
        w1.assign(n + 1, std::vector<T>(m + 1, T()));
        w2.assign(n + 1, std::vector<T>(m + 1, T()));
        w3.assign(n + 1, std::vector<T>(m + 1, T()));
        w4.assign(n + 1, std::vector<T>(m + 1, T()));
    }
    void add(std::vector<std::vector<T>> &w, int x, int y, T k)
    {
        for (int i = x; i <= n; i += i & -i)
        {
            for (int j = y; j <= m; j += j & -j)
                w[i][j] += k;
        }
    }
    void add(int x, int y, T k)
    {
        add(w1, x, y, k);
        add(w2, x, y, k * (x - 1));
        add(w3, x, y, k * (y - 1));
        add(w4, x, y, k * (x - 1) * (y - 1));
    }
    void add(int a1, int b1, int a2, int b2, T k)
    {
        a2++, b2++;
        add(a1, b1, k);
        add(a2, b2, k);
        add(a1, b2, -k);
        add(a2, b1, -k);
    }
    T ask(std::vector<std::vector<T>> &w, int x, int y)
    {
        T ans = T();
        for (int i = x; i; i -= i & -i)
        {
            for (int j = y; j; j -= j & -j)
                ans += w[i][j];
        }
        return ans;
    }
    T ask(int x, int y)
    {
        T ans = T();
        ans += x * y * ask(w1, x, y);
        ans -= y * ask(w2, x, y);
        ans -= x * ask(w3, x, y);
        ans += ask(w4, x, y);
        return ans;
    }
    T ask(int a1, int b1, int a2, int b2)
    {
        a1--, b1--;
        return ask(a2, b2) - ask(a1, b2) - ask(a2, b1) + ask(a1, b1);
    }
};