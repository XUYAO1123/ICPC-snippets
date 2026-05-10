std::vector<int> phi, prime;
std::vector<bool> prt, vis;
void sieve(int n)
{
    phi.resize(n + 1);
    prime.clear();
    prt.assign(n + 1, false);
    vis.assign(n + 1, false);
    prt[2] = prt[4] = true;
    phi[1] = 1;
    for (int i = 2; i <= n; i++)
    {
        if (!vis[i])
        {
            vis[i] = true;
            prime.push_back(i);
            phi[i] = i - 1;
        }
        for (auto p : prime)
        {
            if (i * p > n)
                break;
            vis[i * p] = true;
            if (i % p == 0)
            {
                phi[i * p] = phi[i] * p;
                break;
            }
            phi[i * p] = phi[i] * phi[p];
        }
    }
    for (auto p : prime | std::views::drop(1))
    {
        for (int j = p; j <= n; j *= p)
        {
            prt[j] = true;
        }
        for (int j = p * 2; j <= n; j *= p)
        {
            prt[j] = true;
        }
    }
}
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

void solve()
{
    int n, d;
    std::cin >> n >> d;
    if (!prt[n])
    {
        std::cout << "0\n\n";
        return;
    }
    std::vector<int> fac;
    int phin = phi[n];
    for (int i = 2; i <= phin / i; i++)
    {
        if (phin % i != 0)
            continue;
        fac.push_back(i);
        do
        {
            phin /= i;
        } while (phin % i == 0);
    }
    if (phin > 1)
        fac.push_back(phin);
    int g;
    for (int i = 1;; i++)
    {
        bool ok = true;
        if (std::__gcd(i, n) != 1)
            continue;
        for (auto p : fac)
        {
            if (power(i, phi[n] / p, n) == 1)
            {
                ok = false;
                break;
            }
        }
        if (ok)
        {
            g = i;
            break;
        }
    }
    std::vector<int> ans;
    int gpow = 1;
    for (int i = 1; ans.size() < phi[phi[n]]; i++)
    {
        gpow = gpow * g % n;
        if (std::__gcd(phi[n], i) == 1)
            ans.push_back(gpow);
    }
    std::sort(ans.begin(), ans.end());
    std::cout << ans.size() << '\n';
    for (int i = d - 1; i < ans.size(); i += d)
    {
        std::cout << ans[i] << ' ';
    }
    std::cout << '\n';
}
signed main()
{
    std::cin.tie(nullptr);
    std::ios::sync_with_stdio(false);
    std::cout << std::fixed << std::setprecision(10);
    sieve(1e6);
    int T = 1;
    std::cin >> T;
    while (T--)
        solve();
    return 0;
}