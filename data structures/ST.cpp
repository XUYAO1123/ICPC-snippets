struct ST
{
    const int n, k;
    std::vector<int> in;
    std::vector<std::vector<int>> ans;
    ST(int n) : n(n), in(n + 1), k(std::__lg(n))
    {
        ans.resize(k + 1, std::vector<int>(n + 1, -1e18));
    }
    void init()
    {
        for (int i = 1; i <= n; i++)
        {
            ans[0][i] = in[i];
        }
        for (int i = 0, t = 1; i < k; i++, t <<= 1)
        {
            const int T = n - (t << 1) + 1;
            for (int j = 1; j <= T; j++)
            {
                ans[i + 1][j] = std::max(ans[i][j], ans[i][j + t]);
            }
        }
    }
    int get(int l, int r)
    {
        if (l > r)
            std::swap(l, r);
        int len = std::__lg(r - l + 1);
        return std::max(ans[len][l], ans[len][r - (1 << len) + 1]);
    }
};