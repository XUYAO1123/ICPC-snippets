using Z = MLong<P>;
struct Polynomial
{
    const int mod = 998244353;
    const Z proot = 3;
    int n;
    std::vector<Z> z;
    std::vector<int> rev;
    Polynomial(int coef)
    {
        int len = 2ll << std::__lg(coef + 1);
        this->n = len;
        z.resize(len);
        rev.resize(len);
        for (int i = 0; i < len; i++)
        {
            rev[i] = (i & 1) * (n / 2) + rev[i / 2] / 2;
        }
    }
    void modify(int pos, Z val)
    {
        z[pos] = val;
    }
    void ntt(std::vector<Z> &a, int n, int opt)
    {
        for (int i = 0; i < n; i++)
        {
            if (rev[i] < i)
                std::swap(a[i], a[rev[i]]);
        }
        for (int k = 2; k <= n; k *= 2)
        {
            Z gn = power(proot, (mod - 1) / k);
            for (int i = 0; i < n; i += k)
            {
                Z g = 1;
                for (int j = 0; j < k / 2; j++)
                {
                    Z t = a[i + j + k / 2] * g;
                    a[i + j + k / 2] = a[i + j] - t;
                    a[i + j] = a[i + j] + t;
                    g *= gn;
                }
            }
        }
        if (opt == -1)
        {
            std::reverse(a.begin() + 1, a.end());
            Z inv = power((Z)n, mod - 2);
            for (int i = 0; i < n; i++)
                a[i] *= inv;
        }
    }
    void ntt(int opt)
    {
        ntt(z, n, opt);
    }
    void mul(const Polynomial &b)
    {
        assert(n == b.n);
        for (int i = 0; i < n; i++)
            z[i] = z[i] * b.z[i];
    }
};
void solve()
{
    int n, m;
    std::cin >> n >> m;
    Polynomial a(n + m), b(n + m);
    for (int i = 0; i <= n; i++)
    {
        int x;
        std::cin >> x;
        a.modify(i, x);
    }
    for (int i = 0; i <= m; i++)
    {
        int x;
        std::cin >> x;
        b.modify(i, x);
    }
    a.ntt(1);
    b.ntt(1);
    a.mul(b);
    a.ntt(-1);
    for (int i = 0; i <= n + m; i++)
    {
        Z ans = a.z[i];
        std::cout << ans << ' ';
    }
    std::cout << '\n';
}