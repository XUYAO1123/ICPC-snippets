void solve()
{
    int n, p;
    std::cin >> n >> p;
    vector<int> inv(n + 1);
    inv[1] = 1 % p;
    for (int i = 2; i <= n; i++)
    {
        inv[i] = (p - p / i) * inv[p % i] % p;
    }
    for (int i = 1; i <= n; i++)
    {
        std::cout << inv[i] << '\n';
    }
}