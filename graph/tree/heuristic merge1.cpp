struct HLD
{
	int n, sum, hson;
	vector<int> siz, son;
	vector<int> ans, cnt, color;
	std::vector<std::vector<int>> adj;
	HLD(int n) { init(n); }
	void init(int n)
	{
		this->n = n;
		siz.resize(n + 1);
		son.resize(n + 1);
		cnt.resize(n + 1);
		ans.resize(n + 1);
		color.resize(n + 1);
		hson = 0, sum = 0;
		adj.resize(n + 1);
	}
	void add(int u, int v)
	{
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	void dfs1(int u, int fa)
	{
		siz[u] = 1;
		for (auto v : adj[u])
		{
			if (v == fa)
				continue;
			dfs1(v, u);
			siz[u] += siz[v];
			if (siz[v] > siz[son[u]])
				son[u] = v;
		}
	}
	void calc(int u, int fa, int val)
	{
		cnt[color[u]] += val;
		if (cnt[color[u]] == 1 && val == 1)
			sum++;
		if (cnt[color[u]] == 0 && val == -1)
			sum--;
		for (auto v : adj[u])
		{
			if (v == fa || v == hson)
				continue;
			calc(v, u, val);
		}
	}
	void dfs2(int u, int fa, bool opt)
	{
		for (auto v : adj[u])
		{
			if (v == fa || v == son[u])
				continue;
			dfs2(v, u, false);
		}
		if (son[u])
		{
			dfs2(son[u], u, true);
			hson = son[u];
		}
		calc(u, fa, true);
		hson = 0;
		ans[u] = sum;
		if (!opt)
		{
			calc(u, fa, -1);
			sum = 0;
		}
	}
	void work(int root = 1)
	{
		dfs1(root, 0);
		dfs2(root, 0, false);
	}
	int query(int u)
	{
		return ans[u];
	}
};
void solve()
{
	int n;
	std::cin >> n;
	HLD tr(n);
	for (int i = 1; i < n; i++)
	{
		int u, v;
		std::cin >> u >> v;
		tr.add(u, v);
	}
	for (int i = 1; i <= n; i++)
		std::cin >> tr.color[i];
	tr.work();
	int m;
	std::cin >> m;
	while (m--)
	{
		int u;
		std::cin >> u;
		std::cout << tr.query(u) << '\n';
	}
}