struct exCRT
{
    int n;
    std::vector<int> a, m;
    exCRT(int n)
    {
        this->n = n;
        a.resize(n);
        m.resize(n);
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
    int solve()
    {
        int x, y;
        int m1 = m[0], a1 = a[0];
        int ans = a1;
        for (int i = 1; i < n; i++)
        {
            int m2 = m[i], a2 = a[i];
            int na = m1, nb = m2, nc = ((a2 - a1) % m2 + m2) % m2;
            int d = exgcd(na, nb, x, y);
            if (nc % d != 0)
                return -1;
            x = (__int128)nc / d * x % (nb / d);
            ans = a1 + x * m1;
            m1 = m2 / d * m1;
            ans = (ans % m1 + m1) % m1;
            a1 = ans;
        }
        return ans;
    }
};