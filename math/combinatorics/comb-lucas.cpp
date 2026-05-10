struct Comb
{
    i64 p;
    std::vector<i64> fac;
    Comb(i64 p)
    {
        this->p = p;
        fac.resize(p + 1);
        fac[0] = 1;
        for (int i = 1; i <= p; i++)
            fac[i] = fac[i - 1] * i % p;
    }
    i64 power(i64 a, i64 b)
    {
        i64 res = 1 % p;
        while (b)
        {
            if (b & 1)
                res = res * a % p;
            a = a * a % p;
            b >>= 1;
        }
        return res;
    }
    i64 C(i64 n, i64 m)
    {
        if (m > n)
            return 0;
        i64 ans = fac[n] * power(fac[m], p - 2) % p * power(fac[n - m], p - 2) % p;
        return ans;
    }
    i64 lucas(i64 n, i64 m)
    {
        if (m == 0)
            return 1;
        return C(n % p, m % p) * lucas(n / p, m / p) % p;
    }
};