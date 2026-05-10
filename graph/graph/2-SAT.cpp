struct Twosat
{ // n
    int n;
    std::vector<std::vector<int>> e;
    std::vector<bool> ans;
    Twosat(int n)
    {
        init(n);
    }
    void init(int n)
    {
        this->n = n;
        e.assign(n << 1, {});
        ans.resize(n);
    }
    void add(int u, bool f, int v, bool g)
    {
        // u==f or v==g
        e[u * 2 + !f].push_back(v * 2 + g);
        e[v * 2 + !g].push_back(u * 2 + f);
    }
    bool satisfiable()
    {
        std::vector<int> bel(n * 2, -1), dfn(n * 2, -1), low(n * 2, -1);
        std::vector<int> stk;
        int cur = 0, cnt = 0;
        std::function<void(int)> tarjan = [&](int u)
        {
            dfn[u] = low[u] = cur++;
            stk.push_back(u);
            for (auto v : e[u])
            {
                if (dfn[v] == -1)
                {
                    tarjan(v);
                    low[u] = std::min(low[u], low[v]);
                }
                else if (bel[v] == -1)
                {
                    low[u] = std::min(low[u], dfn[v]);
                }
            }
            if (dfn[u] == low[u])
            {
                int v;
                do
                {
                    v = stk.back();
                    bel[v] = cnt;
                    stk.pop_back();
                } while (v != u);
                cnt++;
            }
        };
        for (int i = 0; i < n * 2; i++)
        {
            if (dfn[i] == -1)
                tarjan(i);
        }
        for (int i = 0; i < n; i++)
        {
            if (bel[i << 1] == bel[i << 1 | 1])
                return false;
            ans[i] = bel[i << 1] > bel[i << 1 | 1];
        }
        return true;
    }
    std::vector<bool> answer() { return ans; }
};