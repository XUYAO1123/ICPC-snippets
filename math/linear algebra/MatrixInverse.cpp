const int MOD = 1e9 + 7;
struct Matrix
{
    int k;
    std::vector<vector<int>> a;
    Matrix(int k = 2) { init(k); }
    void init(int k)
    {
        this->k = k;
        a.assign(k, vector<int>(k, 0));
    }
    Matrix operator+(const Matrix &other) const
    {
        Matrix res(k);
        for (int i = 0; i < k; i++)
        {
            for (int j = 0; j < k; j++)
            {
                res.a[i][j] = a[i][j] + other.a[i][j];
                res.a[i][j] = ((res.a[i][j] % MOD) + MOD) % MOD;
            }
        }
        return res;
    }
    Matrix operator-(const Matrix &other) const
    {
        Matrix res(k);
        for (int i = 0; i < k; i++)
        {
            for (int j = 0; j < k; j++)
            {
                res.a[i][j] = a[i][j] - other.a[i][j];
                res.a[i][j] = ((res.a[i][j] % MOD) + MOD) % MOD;
            }
        }
        return res;
    }
    Matrix operator*(const Matrix &other) const
    {
        Matrix res(k);
        for (int i = 0; i < k; i++)
        {
            for (int t = 0; t < k; t++)
            {
                for (int j = 0; j < k; j++)
                {
                    res.a[i][j] += a[i][t] * other.a[t][j];
                    res.a[i][j] = ((res.a[i][j] % MOD) + MOD) % MOD;
                }
            }
        }
        return res;
    }
    Matrix power(i64 n) const
    {
        Matrix res(k), x(k);
        for (int i = 0; i < k; i++)
        {
            res.a[i][i] = 1;
            for (int j = 0; j < k; j++)
                x.a[i][j] = a[i][j];
        }
        while (n)
        {
            if (n & 1)
                res = res * x;
            x = x * x;
            n >>= 1;
        }
        return res;
    }
    void show()
    {
        for (int i = 0; i < k; i++)
        {
            for (int j = 0; j < k; j++)
            {
                std::cout << a[i][j] << " \n"[j == k - 1];
            }
        }
    }
    i64 power(i64 x, i64 n)
    {
        i64 res = 1 % MOD;
        while (n)
        {
            if (n & 1)
                res = res * x % MOD;
            x = x * x % MOD;
            n >>= 1;
        }
        return res;
    }
    int inverse()
    {
        Matrix I(k);
        for (int i = 0; i < k; i++)
            I.a[i][i] = 1;
        for (int cur = 0, pit; cur < k; cur++)
        {
            for (pit = cur; pit < k; pit++)
            {
                if (a[pit][cur])
                    break;
            }
            if (pit == k)
                return -1;
            if (pit != cur)
            {
                swap(a[pit], a[cur]);
                swap(I.a[pit], I.a[cur]);
            }
            int tmp = power(a[cur][cur], MOD - 2);
            for (int j = cur; j < k; j++)
            {
                a[cur][j] = a[cur][j] * tmp % MOD;
            }
            for (int j = 0; j < k; j++)
            {
                I.a[cur][j] = I.a[cur][j] * tmp % MOD;
            }
            for (int i = 0; i < k; i++)
            {
                if (i == cur || a[i][cur] == 0)
                    continue;
                tmp = a[i][cur];
                for (int j = cur; j < k; j++)
                {
                    a[i][j] -= tmp * a[cur][j];
                    a[i][j] = ((a[i][j] % MOD) + MOD) % MOD;
                }
                for (int j = 0; j < k; j++)
                {
                    I.a[i][j] -= tmp * I.a[cur][j];
                    I.a[i][j] = ((I.a[i][j] % MOD) + MOD) % MOD;
                }
            }
        }
        *this = I;
        return k;
    }
};
void solve()
{
    int n;
    std::cin >> n;
    Matrix m(n);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            std::cin >> m.a[i][j];
    }
    if (m.inverse() == -1)
        std::cout << "No Solution\n";
}