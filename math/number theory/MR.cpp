i64 power(i64 a, i64 b, i64 m)
{
    i64 res = 1ll % m;
    while (b)
    {
        if (b & 1)
            res = (__int128)res * a % m;
        a = (__int128)a * a % m;
        b >>= 1;
    }
    return res;
}
vector<int> A1{2, 7, 61};
vector<i64> A2{2, 325, 9375, 28178, 450775, 9780504, 1795265022};
template <typename T>
bool MR(T n)
{
    if (n < 3 || ~n & 1)
        return n == 2;
    T u = n - 1, t = 0;
    while (~u & 1)
    {
        u >>= 1;
        ++t;
    }
    for (auto a : A2)
    {
        a %= n;
        if (a == 0)
            continue;
        T v = power(a, u, n);
        if (v == 1)
            continue;
        T s;
        for (s = 0; s < t; s++)
        {
            if (v == n - 1)
                break;
            v = (__int128)v * v % n;
        }
        if (s == t)
            return false;
    }
    return true;
}