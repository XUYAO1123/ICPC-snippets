std::vector<int> primes, mu;
std::vector<bool> vis;
void sieve(int n)
{
    vis.assign(n + 1, false);
    mu.assign(n + 1, 0);
    primes.clear();
    mu[1] = 1;
    for (int i = 2; i <= n; i++)
    {
        if (!vis[i])
        {
            vis[i] = true;
            primes.push_back(i);
            mu[i] = -1;
        }
        for (auto p : primes)
        {
            if (i * p > n)
                break;
            vis[i * p] = true;
            if (i % p == 0)
            {
                mu[i * p] = 0;
                break;
            }
            mu[i * p] = -mu[i];
        }
    }
}