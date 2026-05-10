template <i64 P>
constexpr void orfwt(std::vector<MInt<P>> &a, int opt = 1)
{

    int n = a.size();
    assert(n == 1ll << std::__lg(n));
    for (int len = 2; len <= n; len <<= 1)
    {
        int k = len >> 1;
        for (int i = 0; i < n; i += len)
        {
            for (int j = 0; j < k; j++)
            {
                a[i + j + k] += a[i + j] * opt;
            }
        }
    }
}
template <i64 P>
constexpr void andfwt(std::vector<MInt<P>> &a, int opt = 1)
{

    int n = a.size();
    assert(n == 1ll << std::__lg(n));
    for (int len = 2; len <= n; len <<= 1)
    {
        int k = len >> 1;
        for (int i = 0; i < n; i += len)
        {
            for (int j = 0; j < k; j++)
            {
                a[i + j] += a[i + j + k] * opt;
            }
        }
    }
}
template <i64 P>
constexpr void xorfwt(std::vector<MInt<P>> &a, int opt = 1)
{

    int n = a.size();
    assert(n == 1ll << std::__lg(n));
    for (int len = 2; len <= n; len <<= 1)
    {
        int k = len >> 1;
        for (int i = 0; i < n; i += len)
        {
            for (int j = 0; j < k; j++)
            {
                auto u = a[i + j], v = a[i + j + k];
                if (opt == 1)
                {
                    a[i + j] = u + v;
                    a[i + j + k] = u - v;
                }
                else if (opt == -1)
                {
                    a[i + j] = (u + v) / 2;
                    a[i + j + k] = (u - v) / 2;
                }
            }
        }
    }
}
template <i64 P>
constexpr void xnorfwt(std::vector<MInt<P>> &a, int opt = 1)
{

    int n = a.size();
    assert(n == 1ll << std::__lg(n));
    for (int len = 2; len <= n; len <<= 1)
    {
        int k = len >> 1;
        for (int i = 0; i < n; i += len)
        {
            for (int j = 0; j < k; j++)
            {
                auto u = a[i + j], v = a[i + j + k];
                if (opt == 1)
                {
                    a[i + j] = v - u;
                    a[i + j + k] = v + u;
                }
                else if (opt == -1)
                {
                    a[i + j] = (v - u) / 2;
                    a[i + j + k] = (v + u) / 2;
                }
            }
        }
    }
}