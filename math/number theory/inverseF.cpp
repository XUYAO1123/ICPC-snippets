int power(int a, int b, int p)
{
    int res = 1 % p;
    while (b)
    {
        if (b & 1)
            res = res * a % p;
        a = a * a % p;
        b >>= 1;
    }
    return res;
}
void solve()
{
    int x, p;
    std::cin >> x >> p;
    std::cout << power(x, p - 2, p) << '\n';
}