struct Polynomial
{
    const double PI = acos(-1.0);
    struct Complex
    {
        double x, y;
        Complex(double _x = 0.0, double _y = 0.0)
        {
            x = _x;
            y = _y;
        }
        Complex operator-(const Complex &rhs) const
        {
            return Complex(x - rhs.x, y - rhs.y);
        }
        Complex operator+(const Complex &rhs) const
        {
            return Complex(x + rhs.x, y + rhs.y);
        }
        Complex operator*(const Complex &rhs) const
        {
            return Complex(x * rhs.x - y * rhs.y, x * rhs.y + y * rhs.x);
        }
    };
    int n;
    std::vector<Complex> c;
    Polynomial(int coef)
    {
        int len = 2ll << std::__lg(coef + 1);
        this->n = len;
        c.resize(len);
    }
    void modify(int pos, int val) { c[pos] = Complex(val, 0); }
    void change(std::vector<Complex> &y, int len)
    {
        for (int i = 1, j = len / 2; i < len - 1; i++)
        {
            if (i < j)
                std::swap(y[i], y[j]);
            int k = len / 2;
            while (j >= k)
            {
                j -= k;
                k /= 2;
            }
            if (j < k)
                j += k;
        }
    }
    // std::vector<int> rev;
    // void change(std::vector<Complex> &y,int len){
    // for(int i=0;i<len;i++){
    // rev[i]=rev[i>>1]>>1;
    // if(i&1)rev[i]|=len>>1;
    // }
    // for(int i=0;i<len;i++){
    // if(i<rev[i])std::swap(y[i],y[rev[i]]);
    // }
    // }
    void fft(std::vector<Complex> &y, int len, int opt)
    {
        change(y, len);
        for (int h = 2; h <= n; h <<= 1)
        {
            Complex wn(cos(2.0 * PI / h), sin(2.0 * PI * opt / h));
            for (int j = 0; j < len; j += h)
            {
                Complex w(1, 0);
                for (int k = j; k < j + h / 2; k++)
                {
                    Complex u = y[k];
                    Complex t = w * y[k + h / 2];
                    y[k] = u + t;
                    y[k + h / 2] = u - t;
                    w = w * wn;
                }
            }
        }
        if (opt == -1)
        {
            for (int i = 0; i < len; i++)
                y[i].x /= len;
        }
    }
    void fft(int opt)
    {
        fft(c, n, opt);
    }
    void mul(const Polynomial &b)
    {
        assert(n == b.n);
        for (int i = 0; i < n; i++)
            c[i] = c[i] * b.c[i];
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
    a.fft(1);
    b.fft(1);
    a.mul(b);
    a.fft(-1);
    for (int i = 0; i <= n + m; i++)
    {
        int ans = a.c[i].x + 0.5;
        std::cout << ans << ' ';
    }
    std::cout << '\n';
}