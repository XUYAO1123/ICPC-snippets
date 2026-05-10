constexpr int maxn = 100;
template <typename T>
struct Matrix
{
    int k;
    std::array<std::array<T, maxn>, maxn> m;
    Matrix(int k = maxn) { init(k); }
    void init(int k)
    {
        this->k = k;
        for (int i = 0; i < k; i++)
        {
            for (int j = 0; j < k; j++)
                m[i][j] = T();
        }
    }
    Matrix operator+(const Matrix &other) const
    {
        Matrix res(k);
        for (int i = 0; i < k; i++)
        {
            for (int j = 0; j < k; j++)
            {
                res.m[i][j] = m[i][j] + other.m[i][j];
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
                res.m[i][j] = m[i][j] - other.m[i][j];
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
                    res.m[i][j] += m[i][t] * other.m[t][j];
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
            res.m[i][i] = 1;
            for (int j = 0; j < k; j++)
                x.m[i][j] = m[i][j];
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
                std::cout << m[i][j] << " \n"[j == k - 1];
            }
        }
    }
};