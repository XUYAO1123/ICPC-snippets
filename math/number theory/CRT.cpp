struct CRT
{
    int n, M, ans;
    std::vector<int> a, m, Mi;
    CRT(int n)
    {
        this->n = n;
        M = 1;
        ans = 0;
        a.resize(n);
        m.resize(n);
        Mi.resize(n);
    }
    template <typename T>
    T exgcd(T a, T b, T &x, T &y)
    {
        if (!b)
        {
            x = 1, y = 0;
            return a;
        }
        T d = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
    void solve()
    {
        for (int i = 0; i < m.size(); i++)
            M *= m[i];
        for (int i = 0; i < n; i++)
        {
            Mi[i] = M / m[i];
            int x = 0, y = 0;
            int d = exgcd(Mi[i], m[i], x, y);
            ans += a[i] * Mi[i] % M * x;
            ans = (ans % M + M) % M;
        }
    }
};