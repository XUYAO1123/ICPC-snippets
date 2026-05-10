struct DLX
{
	const int maxpoints = 6000;
	vector<int> stk;
	int n, m, tot, ans;
	vector<int> first, siz;
	vector<int> L, R, U, D;
	vector<int> col, row;
	DLX(int r, int c) { build(r, c); }
	void build(int r, int c)
	{
		L.resize(maxpoints);
		R.resize(maxpoints);
		U.resize(maxpoints);
		D.resize(maxpoints);
		col.resize(maxpoints);
		row.resize(maxpoints);
		stk.resize(r + 1);
		n = r, m = c;
		for (int i = 0; i <= c; i++)
		{
			L[i] = i - 1, R[i] = i + 1;
			U[i] = D[i] = i;
		}
		L[0] = c, R[c] = 0, tot = c;
		first.assign(r + 1, 0);
		siz.assign(c + 1, 0);
	}
	void insert(int r, int c)
	{
		col[++tot] = c, row[tot] = r, ++siz[c];
		D[tot] = D[c], U[D[c]] = tot, U[tot] = c, D[c] = tot;
		if (!first[r])
		{
			first[r] = L[tot] = R[tot] = tot;
		}
		else
		{
			R[tot] = R[first[r]], L[R[first[r]]] = tot;
			L[tot] = first[r], R[first[r]] = tot;
		}
	}
	void remove(int c)
	{
		L[R[c]] = L[c], R[L[c]] = R[c];
		for (int i = D[c]; i != c; i = D[i])
		{
			for (int j = R[i]; j != i; j = R[j])
			{
				U[D[j]] = U[j];
				D[U[j]] = D[j];
				siz[col[j]]--;
			}
		}
	}
	void recover(int c)
	{
		for (int i = U[c]; i != c; i = U[i])
		{
			for (int j = L[i]; j != i; j = L[j])
			{
				U[D[j]] = D[U[j]] = j;
				siz[col[j]]++;
			}
		}
		L[R[c]] = R[L[c]] = c;
	}
	bool dance(int dep)
	{
		if (!R[0])
		{
			ans = dep;
			return true;
		}
		int c = R[0];
		for (int i = R[0]; i != 0; i = R[i])
		{
			if (siz[i] < siz[c])
				c = i;
		}
		remove(c);
		for (int i = D[c]; i != c; i = D[i])
		{
			stk[dep] = row[i];
			for (int j = R[i]; j != i; j = R[j])
				remove(col[j]);
			if (dance(dep + 1))
				return true;
			for (int j = L[i]; j != i; j = L[j])
				recover(col[j]);
		}
		recover(c);
		return false;
	}
};