std::vector<int> primes, f, cnt;
std::vector<bool> vis;
void sieve(int n)
{
    vis.assign(n + 1, false);
    f.assign(n + 1, 0);
    cnt.assign(n + 1, 0);
    primes.clear();
    f[1] = 1;
    for (int i = 2; i <= n; i++)
    {
        if (!vis[i])
        {
            vis[i] = true;
            primes.push_back(i);
            f[i] = cal(i, 1);
            cnt[i] = 1;
        }
        for (auto p : primes)
        {
            if (i * p > n)
                break;
            vis[i * p] = true;
            if (i % p == 0)
            {
                cnt[i * p] = cnt[i] + 1;
                f[i * p] = f[i] / cal(p, cnt[i]) * cal(p, cnt[i] + 1);
                break;
            }
            cnt[i * p] = 1;
            f[i * p] = f[i] * f[p];
        }
    }
}