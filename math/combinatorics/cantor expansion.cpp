void solve()
{
    int n;
    std::cin >> n;
    Fenwick<int> tr(n);
    std::vector<int> fac(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        fac[i] = fac[i - 1] * i % mod;
        tr.add(i, 1);
    }
    int ans = 1;
    for (int i = 1; i <= n; i++)
    {
        int x;
        std::cin >> x;
        ans += tr.sum(x - 1) * fac[n - i] % mod;
        ans %= mod;
        tr.add(x, -1);
    }
    std::cout << ans << '\n';
}

void solve()
{
    int n, k;
    std::cin >> n >> k;
    k--;
    std::vector<int> ans(n);
    std::vector<int> fac(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; i++)
        fac[i] = fac[i - 1] * i;
    std::vector<bool> st(n + 1, false);
    for (int i = 0; i < n; i++)
    {
        int cnt = k / fac[n - i - 1];
        k %= fac[n - i - 1];
        for (int j = 1; j <= n; j++)
        {
            if (st[j])
                continue;
            if (cnt == 0)
            {
                st[j] = true;
                ans[i] = j;
                break;
            }
            cnt--;
        }
    }
    for (int i = 0; i < n; i++)
        std::cout << ans[i] << ' ';
    std::cout << '\n';
}