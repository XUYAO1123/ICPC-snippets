struct determinant
{
    int n, mod;
    std::vector<std::vector<int>> A;
    determinant(int n = 1, int mod = 998244353)
    {
        this->n = n;
        this->mod = mod;
        A.assign(n, std::vector<int>(n));
    }

    int solve()
    {
        int sign = 0;
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                while (A[i][i])
                {
                    int div = A[j][i] / A[i][i];
                    for (int k = i; k < n; k++)
                    {
                        A[j][k] = ((A[j][k] - div * A[i][k] % mod) + mod) % mod;
                    }
                    swap(A[i], A[j]);
                    sign ^= 1;
                }
                swap(A[i], A[j]);
                sign ^= 1;
            }
        }
        int ans = (sign == 0 ? 1 : mod - 1);
        for (int i = 0; i < n; i++)
            ans = ans * A[i][i] % mod;
        return ans;
    }
};