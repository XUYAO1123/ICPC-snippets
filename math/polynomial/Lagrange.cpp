struct Lagrange
{
    std::vector<Z> fac, inv;
    Lagrange(int n)
    {
        fac.resize(n + 1);
        inv.resize(n + 1);
        fac[0] = 1;
        for (int i = 1; i <= n; i++)
            fac[i] = fac[i - 1] * i;
        inv[n] = fac[n].inv();
        for (int i = n - 1; i >= 0; i--)
            inv[i] = inv[i + 1] * (i + 1);
    }
    Z cal(std::vector<Z> &y, int n, int k)
    {
        if (k <= n)
            return y[k];
        std::vector<Z> pre(n + 1), suf(n + 1);
        pre[0] = suf[n] = 1;
        for (int i = 1; i <= n; i++)
        {
            pre[i] = pre[i - 1] * (Z)(k - i + 1);
        }
        for (int i = n - 1; i >= 0; i--)
        {
            suf[i] = suf[i + 1] * (Z)(k - i - 1);
        }
        for (int i = 0; i <= n; i++)
        {
            pre[i] *= inv[i];
            suf[i] *= inv[n - i];
            if ((n - i) & 1)
                suf[i] = -suf[i];
        }
        Z ans = 0;
        for (int i = 0; i <= n; i++)
        {
            ans += pre[i] * suf[i] * y[i];
        }
        return ans;
    }
};