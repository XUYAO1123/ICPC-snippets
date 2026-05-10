struct Treap
{
	struct node
	{
		int l, r;
		int key, pri;
		int sz;
	};
	int idx, root;
	std::vector<node> tr;
	std::mt19937 rng;
	Treap(int n)
	{
		tr.resize(n + 1);
		idx = 0;
		root = 0;
		std::random_device rnd;
		rng.seed(rnd());
	}
	int newnode(int x)
	{
		idx++;
		tr[idx].sz = 1;
		tr[idx].l = tr[idx].r = 0;
		tr[idx].key = x;
		tr[idx].pri = rng();
		return idx;
	}
	void pushup(int u)
	{
		tr[u].sz = tr[tr[u].l].sz + tr[tr[u].r].sz + 1;
	}
	void rotate(int &o, int d)
	{
		int k;
		if (d == 1)
		{
			k = tr[o].r;
			tr[o].r = tr[k].l;
			tr[k].l = o;
		}
		else
		{
			k = tr[o].l;
			tr[o].l = tr[k].r;
			tr[k].r = o;
		}
		tr[k].sz = tr[o].sz;
		pushup(o);
		o = k;
	}
	void insert(int &u, int x)
	{
		if (u == 0)
		{
			u = newnode(x);
			return;
		}
		tr[u].sz++;
		if (x >= tr[u].key)
			insert(tr[u].r, x);
		else
			insert(tr[u].l, x);
		if (tr[u].l != 0 && tr[u].pri > tr[tr[u].l].pri)
			rotate(u, 0);
		if (tr[u].r != 0 && tr[u].pri > tr[tr[u].r].pri)
			rotate(u, 1);
		pushup(u);
	}
	void insert(int x) { insert(root, x); }
	void del(int &u, int x)
	{
		tr[u].sz--;
		if (tr[u].key == x)
		{
			if (tr[u].l == 0 && tr[u].r == 0)
			{
				u = 0;
				return;
			}
			if (tr[u].l == 0 || tr[u].r == 0)
			{
				u = tr[u].l + tr[u].r;
				return;
			}
			if (tr[tr[u].l].pri < tr[tr[u].r].pri)
			{
				rotate(u, 0);
				del(tr[u].r, x);
				return;
			}
			else
			{
				rotate(u, 1);
				del(tr[u].l, x);
				return;
			}
		}
		if (tr[u].key >= x)
			del(tr[u].l, x);
		else
			del(tr[u].r, x);
		pushup(u);
	}
	void del(int x) { del(root, x); }
	int rank(int u, int x)
	{
		if (u == 0)
			return 0;
		if (x > tr[u].key)
			return tr[tr[u].l].sz + 1 + rank(tr[u].r, x);
		return rank(tr[u].l, x);
	}
	int rank(int x) { return rank(root, x); }
	int kth(int u, int k)
	{
		if (k == tr[tr[u].l].sz + 1)
			return tr[u].key;
		if (k > tr[tr[u].l].sz + 1)
			return kth(tr[u].r, k - tr[tr[u].l].sz - 1);
		if (k < tr[tr[u].l].sz + 1)
			return kth(tr[u].l, k);
	}
	int kth(int k) { return kth(root, k); }
	int pre(int u, int x)
	{
		if (u == 0)
			return 0;
		if (tr[u].key >= x)
			return pre(tr[u].l, x);
		int tmp = pre(tr[u].r, x);
		if (tmp == 0)
			return tr[u].key;
		return tmp;
	}
	int pre(int x) { return pre(root, x); }
	int suc(int u, int x)
	{
		if (u == 0)
			return 0;
		if (tr[u].key <= x)
			return suc(tr[u].r, x);
		int tmp = suc(tr[u].l, x);
		if (tmp == 0)
			return tr[u].key;
		return tmp;
	}
	int suc(int x) { return suc(root, x); }
};
void solve()
{
	int n;
	std::cin >> n;
	Treap tr(n);
	while (n--)
	{
		int op, x;
		std::cin >> op >> x;
		switch (op)
		{
		case 1:
			tr.insert(x);
			break;
		case 2:
			tr.del(x);
			break;
		case 3:
			std::cout << tr.rank(x) + 1 << '\n';
			break;
		case 4:
			std::cout << tr.kth(x) << '\n';
			break;
		case 5:
			std::cout << tr.pre(x) << '\n';
			break;
		case 6:
			std::cout << tr.suc(x) << '\n';
			break;
		}
	}
}