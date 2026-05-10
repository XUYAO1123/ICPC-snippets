std::vector<int> primes, phi;
std::vector<bool> vis;
void sieve(int n)
{
    vis.assign(n + 1, false);
    phi.assign(n + 1, 0);
    primes.clear();
    phi[1] = 1;
    for (int i = 2; i <= n; i++)
    {
        if (!vis[i])
        {
            vis[i] = true;
            primes.push_back(i);
            phi[i] = i - 1;
        }
        for (auto p : primes)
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
}