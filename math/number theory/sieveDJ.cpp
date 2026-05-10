const int N = 10000010;
std::vector<int> primes, phi, mu;
std::vector<bool> vis;
void sieve(int n)
{
    vis.assign(n + 1, false);
    phi.assign(n + 1, 0);
    mu.assign(n + 1, 0);
    primes.clear();
    phi[1] = 1;
    mu[1] = 1;
    for (int i = 2; i <= n; i++)
    {
        if (!vis[i])
        {
            vis[i] = true;
            primes.push_back(i);
            phi[i] = i - 1;
            mu[i] = -1;
        }
        for (auto p : primes)
        {
            if (i * p > n)
                break;
            vis[i * p] = true;
            if (i % p == 0)
            {
                phi[i * p] = phi[i] * p;
                mu[i * p] = 0;
                break;
            }
            phi[i * p] = phi[i] * phi[p];
            mu[i * p] = -mu[i];
        }
    }
}
std::unordered_map<int, int> summu, sumphi;
void init()
{
    // int lstmu=0,lstphi=0;
    // for(int i=1;i<=N;i++){
    // summu[i]=lstmu+mu[i];
    // lstmu=summu[i];
    // sumphi[i]=lstphi+phi[i];
    // lstphi=sumphi[i];
    // }
    for (int i = 1; i <= N; i++)
    {
        mu[i] += mu[i - 1];
        phi[i] += phi[i - 1];
    }
}
void solve()
{
    int n;
    std::cin >> n;
    auto calphi = [&](auto self, int x)
    {
        if (x <= N)
            return phi[x];
        if (sumphi[x])
            return sumphi[x];
        int res = x * (x + 1) / 2;
        for (int l = 2, r; l <= x; l = r + 1)
        {
            r = x / (x / l);
            res -= (r - l + 1) * self(self, x / l);
        }
        return sumphi[x] = res;
    };
    auto calmu = [&](auto self, int x)
    {
        if (x <= N)
            return mu[x];
        if (summu[x])
            return summu[x];
        int res = 1;
        for (int l = 2, r; l <= x; l = r + 1)
        {
            r = x / (x / l);
            res -= (r - l + 1) * self(self, x / l);
        }
        return summu[x] = res;
    };
    int ans1 = calphi(calphi, n), ans2 = calmu(calmu, n);
    std::cout << ans1 << ' ' << ans2 << '\n';
}
signed main()
{
    std::cin.tie(nullptr);
    std::ios::sync_with_stdio(false);
    std::cout << std::fixed << std::setprecision(10);
    sieve(N);
    init();
    int T = 1;
    std::cin >> T;
    while (T--)
        solve();
    return 0;
}