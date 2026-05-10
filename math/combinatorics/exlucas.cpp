struct Comb
{
    std::vector<i64> p, prime;
    Comb(i64 P)
    {
        for (i64 i = 2; i <= P / i; i++)
        {
            if (P % i != 0)
                continue;
            prime.push_back(i);
            p.push_back(1);
            while (P % i == 0)
            {
                p.back() *= i;
                P /= i;
            }
        }
        if (P > 1)
        {
            prime.push_back(P);
            p.push_back(P);
        }
    }
    i64 power(i64 a, i64 b, i64 mod)
    {
        i64 res = 1 % mod;
        while (b)
        {
            if (b & 1)
                res = res * a % mod;
            a = a * a % mod;
            b >>= 1;
        }
        return res;
    }
    i64 exgcd(i64 a, i64 b, i64 &x, i64 &y)
    {
        if (!b)
        {
            x = 1, y = 0;
            return a;
        }
        i64 d = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
    i64 inv(i64 a, i64 p)
    {
        i64 x, y;
        i64 d = exgcd(a, p, x, y);
        return d == 1 ? (x % p + p) % p : -1;
    }
    i64 CRT(std::vector<i64> const &a)
    {
        i64 x, y;
        i64 m1 = p[0], a1 = a[0];
        i64 ans = a1;
        for (i64 i = 1; i < a.size(); i++)
        {
            i64 m2 = p[i], a2 = a[i];
            i64 na = m1, nb = m2, nc = ((a2 - a1) % m2 + m2) % m2;
            i64 d = exgcd(na, nb, x, y);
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
    i64 exlucas(i64 n, i64 m)
    {
        std::vector<i64> a(p.size());
        for (i64 i = 0; i < p.size(); i++)
            a[i] = multilucas(n, m, prime[i], p[i]);
        return CRT(a);
    }
    i64 multilucas(i64 n, i64 m, i64 p, i64 mod)
    {
        i64 cnt = 0;
        for (i64 i = n; i; i /= p)
            cnt += i / p;
        for (i64 i = m; i; i /= p)
            cnt -= i / p;
        for (i64 i = n - m; i; i /= p)
            cnt -= i / p;
        i64 res = power(p, cnt, mod) * cal(n, p, mod) % mod * inv(cal(m, p, mod), mod) % mod * inv(cal(n - m, p, mod), mod) % mod;
        return res;
    }
    i64 cal(i64 n, i64 p, i64 mod)
    {
        if (n == 0)
            return 1;
        i64 s = 1;
        for (i64 i = 1; i <= mod; i++)
        {
            if (i % p)
                s = s * i % mod;
        }
        s = power(s, n / mod, mod);
        for (i64 i = n / mod * mod + 1; i <= n; i++)
        {
            if (i % p)
                s = i % mod * s % mod;
        }
        return s * cal(n / p, p, mod) % mod;
    }
};