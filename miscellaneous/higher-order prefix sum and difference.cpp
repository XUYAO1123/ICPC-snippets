void solve()
{
	int n, k;
	std::cin >> n >> k;
	Poly p(n), ki(n);
	for (int i = 0; i < n; i++)
		std::cin >> p[i];
	k = (k % P + P) % P;
	ki[0] = 1;
	for (int i = 1; i < n; i++)
	{
		ki[i] = ki[i - 1] / i * (k + i - 1);
	}
	p *= ki;
	for (int i = 0; i < n; i++)
	{
		std::cout << p[i] << ' ';
	}
	std::cout << '\n';
}