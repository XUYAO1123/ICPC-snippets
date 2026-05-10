// 素数p
std::random_device rd;
std::mt19937 rng(rd());
i64 w2, p;
struct com
{
    i64 re, im;
    com(i64 a, i64 b) : re(a), im(b) {}
    com operator*(const com &other)
    {
        i64 x = (re * other.re % p + im * other.im % p * w2 % p) % p;
        i64 y = (re * other.im % p + im * other.re % p) % p;
        x = (x + p) % p;
        y = (y + p) % p;
        return com(x, y);
    }
    com power(int k, int p)
    {
        com a(re, im), res(1, 0);
        while (k)
        {
            if (k & 1)
                res = res * a;
            a = a * a;
            k >>= 1;
        }
        return res;
    }
};
i64 power(i64 a, i64 b, i64 p)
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
i64 cipolla(i64 n, i64 p)
{
    n %= p;
    if (power(n, (p - 1) / 2, p) == p - 1)
        return -1;
    i64 a;
    while (true)
    {
        a = rng() % p;
        w2 = ((__int128)a * a - n) % p;
        w2 = (w2 + p) % p;
        if (power(w2, (p - 1) / 2, p) == p - 1)
            break;
    }

    com x(a, 1);
    return x.power((p + 1) / 2, p).re;
}
void solve()
{
    int n;
    std::cin >> n >> p;
    if (!n)
    {
        std::cout << "0\n";
        return;
    }
    if (p == 2)
    {
        if (n == 1)
        {
            std::cout << "1\n";
        }
        else
        {
            std::cout << "-1\n";
        }
        return;
    }
    int ans1 = cipolla(n, p);
    int ans2 = p - ans1;
    if (ans1 == -1)
    {
        std::cout << "-1\n";
    }
    else
    {
        if (ans2 == ans1)
        {
            std::cout << ans1 << '\n';
        }
        if (ans2 < ans1)
            std::swap(ans1, ans2);
        std::cout << ans1 << ' ' << ans2 << '\n';
    }
}