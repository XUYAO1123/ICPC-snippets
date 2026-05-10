constexpr int maxk = 5;
template <i64 P>
constexpr void D(std::vector<MInt<P>> &a, int cnt = 1)
{
	while (cnt--)
	{
		for (int i = a.size() - 1; i; i--)
		{
			a[i] -= a[i - 1];
		}
	}
}
template <i64 P>
constexpr void Pre(std::vector<MInt<P>> &a, int cnt = 1)
{
	while (cnt--)
	{
		for (int i = 1; i < a.size(); i++)
		{
			a[i] += a[i - 1];
		}
	}
}
template <i64 P>
constexpr MInt<P> f(int x, std::vector<MInt<P>> &c)
{
	Z res = 0, base = 1;
	for (int i = c.size() - 1; i >= 0; i--)
	{
		res += base * c[i];
		base *= x;
	}
	return res;
}
template <i64 P>
constexpr MInt<P> g(int x, std::vector<MInt<P>> &c, int l, int r)
{
	return f(x + r - l + 1, c);
}

void solve()
{
	int n, m, q;
	std::cin >> n >> m >> q;

	std::vector<Z> a(n + 1, 0);
	for (int i = 1; i <= n; i++)
		std::cin >> a[i];
	D(a, maxk + 1);
	while (m--)
	{
		int l, r, k;
		std::cin >> l >> r >> k;
		std::vector<Z> c(k + 1);
		for (int i = 0; i <= k; i++)
			std::cin >> c[i];

		int len = maxk + 1;
		std::vector<Z> coef1(len + 1), coef2(len + 1);
		for (int i = 1; i <= len; i++)
		{
			coef1[i] = f(i, c);
			coef2[i] = g(i, c, l, r);
		}
		D(coef1, maxk + 1);
		D(coef2, maxk + 1);
		for (int i = 1; i <= len; i++)
		{
			if (l + i - 1 <= n)
				a[l + i - 1] += coef1[i];
			if (r + i <= n)
				a[r + i] -= coef2[i];
		}
	}
	Pre(a, maxk + 1 + 1);
	while (q--)
	{
		int l, r;
		std::cin >> l >> r;
		std::cout << a[r] - a[l - 1] << '\n';
	}
}