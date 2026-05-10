struct Tree
{
    int n;
    vector<vector<int>> g;
    Tree(int n)
    {
        this->n = n;
        g.resize(n + 1);
    }
    void add(int x, int y)
    {
        g[x].push_back(y);
        g[y].push_back(x);
    }
    int cog, rem;
    void calcog(int root = 1)
    {
        rem = numeric_limits<int>::max();
        vector<bool> st(n + 1, false);
        auto dfs = [&](auto self, int u) -> int
        {
            st[u] = true;
            int sum = 1, res = 0;
            for (auto v : g[u])
            {
                if (st[v])
                    continue;
                int s = self(self, v);
                res = std::max(res, s);
                sum += s;
            }
            res = std::max(res, n - sum);
            if (rem > res)
            {
                rem = res;
                cog = u;
            }
            return sum;
        };
        dfs(dfs, root);
    }
};