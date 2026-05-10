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
    int extend_gcd(int a, int b, int &x, int &y)
    {
        if (!b)
        {
            x = 1, y = 0;
            return a;
        }
        int d = extend_gcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
    int getinv(int a, int p)
    {
        int x, y;
        int d = extend_gcd(a, p, x, y);
        return d == 1 ? (x % p + p) % p : -1;
    }
    int solve()
    {
        int ans = 1 % mod;
        for (int i = 0; i < n; i++)
        {
            int t = i;
            for (int j = i + 1; j < n; j++)
            {
                if (abs(A[j][i]) > abs(A[t][i]))
                    t = j;
            }
            if (abs(A[t][i]) == 0)
            {
                ans = 0;
                break;
            }
            swap(A[i], A[t]);
            if (i != t)
                ans = (mod - ans) % mod;
            ans = ans * A[i][i] % mod;

            for (int j = n - 1; j >= i; j--)
            {
                A[i][j] = A[i][j] * getinv(A[i][i], mod) % mod;
            }
            for (int j = 0; j < n; j++)
            {
                if (j == i || abs(A[j][i]) == 0)
                    continue;
                for (int k = i + 1; k < n; k++)
                {
                    A[j][k] = ((A[j][k] - A[i][k] * A[j][i] % mod) % mod + mod) % mod;
                }
            }
        }
        return ans;
    }
};