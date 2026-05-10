struct Matrix
{
    int n, m;
    std::vector<std::vector<long double>> A;
    std::vector<long double> x;
    const long double eps = 1e-10;
    Matrix(int n = 1, int m = 1)
    {
        this->n = n;
        this->m = m;
        A.assign(n, std::vector<long double>(m));
        x.resize(n);
    }
    int Gauss()
    {
        int row = 0;
        for (int col = 0; col < m && row < n; col++)
        {
            int t = row;
            for (int i = row; i < n; i++)
            {
                if (abs(A[i][col]) > abs(A[t][col]))
                    t = i;
            }
            if (abs(A[t][col]) < eps)
                continue;
            for (int i = col; i < n; i++)
                swap(A[row][i], A[t][i]);
            swap(x[row], x[t]);
            x[row] /= A[row][col];
            for (int j = m - 1; j >= col; j--)
            {
                A[row][j] /= A[row][col];
            }
            for (int i = row + 1; i < n; i++)
            {
                if (abs(A[i][col]) < eps)
                    continue;
                x[i] -= A[i][col] * x[row];
                for (int j = m - 1; j >= col; j--)
                    A[i][j] -= A[i][col] * A[row][j];
            }
            row++;
        }
        if (row < m)
        {
            for (int i = row; i < n; i++)
            {
                if (abs(x[i]) > eps)
                    return -1;
            }
            return row;
        }
        for (int i = m - 1; i >= 0; i--)
        {
            for (int j = m - 1; j > i; j--)
            {
                x[i] -= x[j] * A[i][j];
            }
        }
        return row;
    }
};