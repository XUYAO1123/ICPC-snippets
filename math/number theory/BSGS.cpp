namespace BSGS
{
    i64 a, b, p;
    map<i64, i64> mp;
    template <typename T>
    T power(T n, T k, T p)
    {
        T res = 1 % p;
        for (; k; k >>= 1)
        {
            if (k & 1)
                res = res * n % p;
            n = n * n % p;
        }
        return res;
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
    template <typename T>
    T inv(T a, T b)
    {
        T x, y;
        exgcd(a, b, x, y);
        return (x % b + b) % b;
    }
    template <typename T>
    T bsgs(T a, T b, T p)
    {
        mp.clear();
        T m = ceil(sqrt(p));
        a %= p;
        b %= p;
        for (int B = 1; B <= m; B++)
        {
            b = b * a % p;
            mp[b] = B;
        }
        T tmp = power(a, m, p);
        b = 1;
        for (int A = 1; A <= m; A++)
        {
            b = b * tmp % p;
            if (mp.count(b))
                return ((A * m - mp[b]) % p + p) % p;
        }
        return -1;
    }
    template <typename T>
    T exbsgs(T a, T b, T p)
    {
        a %= p;
        b %= p;
        if (b == 1 || p == 1)
            return 0;
        T d = __gcd(a, p), k = 0, na = 1;
        while (d > 1)
        {
            if (b % d != 0)
                return -1;
            k++;
            b /= d;
            p /= d;
            na = na * (a / d) % p;
            if (na == b)
                return k;
            d = __gcd(a, p);
        }
        T ans = bsgs(a, b * inv(na, p) % p, p);
        if (ans == -1)
            return -1;
        return ans + k;
    }
}