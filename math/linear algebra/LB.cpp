struct LB
{
    using i64 = long long;
    const int BASE = 63;
    std::vector<int> d, p;
    int cnt, zero;
    LB()
    {
        d.resize(BASE + 1);
        p.resize(BASE + 1);
        cnt = zero = 0;
    }
    bool insert(i64 val)
    {
        for (int i = BASE - 1; i >= 0; i--)
        {
            if (val >> i & 1)
            {
                if (!d[i])
                {
                    d[i] = val;
                    return true;
                }
                val ^= d[i];
            }
        }
        zero = 1;
        return false;
    }
    bool check(i64 val)
    {
        for (int i = BASE - 1; i >= 0; i--)
        {
            if (val >> i & 1)
            {
                if (!d[i])
                    return false;
                val ^= d[i];
            }
        }
        return true;
    }
    i64 max()
    {
        i64 res = 0;
        for (int i = BASE - 1; i >= 0; i--)
        {
            if ((res ^ d[i]) > res)
                res ^= d[i];
        }
        return res;
    }
    i64 min()
    {
        if (zero)
            return 0;
        for (int i = 0; i < BASE; i++)
            if (d[i])
                return d[i];
    }
    void gauss()
    {
        for (int i = BASE - 1; i >= 0; i--)
        {
            for (int j = i - 1; j >= 0; j--)
            {
                if (d[i] >> j & 1)
                    d[i] ^= d[j];
            }
        }
        for (int i = 0; i < BASE; i++)
        {
            if (d[i])
                p[cnt++] = d[i];
        }
    }
    i64 kth(i64 k)
    {
        if (zero)
            k--;
        if (!k)
            return 0;
        if (k >= (1ll << cnt))
            return -1;
        i64 res = 0;
        for (int i = BASE - 1; i >= 0; i--)
            if (k >> i & 1)
                res ^= p[i];
        return res;
    }
    void merge(const LB &b)
    {
        for (int i = BASE - 1; i >= 0; i--)
        {
            if (b.d[i])
                insert(b.d[i]);
        }
    }
};