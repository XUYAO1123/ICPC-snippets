//
g[x1][y1] += d;
g[x2 + 1][y2 + 1] += d;
g[x2 + 1][y1] -= d;
g[x1][y2 + 1] -= d;
//
g[i][j] += g[i - 1][j] + g[i][j - 1] - g[i - 1][j - 1]
           //
           g[x2][y2] -
           g[x1 - 1][y2] - g[x2][y1 - 1] + g[x1 - 1][y1 - 1]

           for (int i = 1; i <= n; i++)
{
    d[mp(x1[i], ya[i], z1[i])] += h[i];
    d[mp(x2[i] + 1, ya[i], z1[i])] -= h[i];
    d[mp(x1[i], y2[i] + 1, z1[i])] -= h[i];
    d[mp(x1[i], ya[i], z2[i] + 1)] -= h[i];
    d[mp(x2[i] + 1, y2[i] + 1, z1[i])] += h[i];
    d[mp(x2[i] + 1, ya[i], z2[i] + 1)] += h[i];
    d[mp(x1[i], y2[i] + 1, z2[i] + 1)] += h[i];
    d[mp(x2[i] + 1, y2[i] + 1, z2[i] + 1)] -= h[i];
}
for (int i = 1; i <= A; i++)
{
    for (int j = 1; j <= B; j++)
    {
        for (int k = 1; k < C; k++)
            d[mp(i, j, k + 1)] += d[mp(i, j, k)];
    }
}
for (int i = 1; i <= A; i++)
{
    for (int k = 1; k <= C; k++)
    {
        for (int j = 1; j < B; j++)
            d[mp(i, j + 1, k)] += d[mp(i, j, k)];
    }
}
for (int k = 1; k <= C; k++)
{
    for (int j = 1; j <= B; j++)
    {
        for (int i = 1; i < A; i++)
            d[mp(i + 1, j, k)] += d[mp(i, j, k)];
    }
}