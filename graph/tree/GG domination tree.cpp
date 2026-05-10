struct Tree
{
    int n, cur;
    std::vector<int> dfn, pos, dfsfa, fa, mn, sdm, idm, dom;
    std::vector<std::vector<int>> g1, g2, sdmg;
    Tree(int num)
    {
        init(num);
    }
    void init(int num)
    {
        this->n = num - 1;
        dfn.assign(num, -1);
        pos.assign(num, -1);
        dfsfa.assign(num, -1);
        fa.resize(num);
        mn.resize(num);
        sdm.resize(num);
        idm.resize(num);
        g1.assign(num, {});
        g2.assign(num, {});
        sdmg.assign(num, {});
        cur = 0;
        dom.assign(num, 0);
    }
    void dfs(int u)
    {
        pos[cur] = u;
        dfn[u] = cur;
        cur++;
        for (auto v : g1[u])
        {
            if (dfn[v] == -1)
            {
                dfs(v);
                dfsfa[v] = u;
            }
        }
    }
    int find(int x)
    {
        if (fa[x] == x)
        {
            return x;
        }
        int tmp = fa[x];
        fa[x] = find(fa[x]);
        if (dfn[sdm[mn[tmp]]] < dfn[sdm[mn[x]]])
        {
            mn[x] = mn[tmp];
        }
        return fa[x];
    }
    void add(int u, int v)
    {
        g1[u].push_back(v);
        g2[v].push_back(u);
    }
    void work(int st = 0)
    {
        dfs(st);
        for (int i = 0; i <= n; i++)
        {
            mn[i] = fa[i] = sdm[i] = i;
        }
        for (int i = cur - 1; i >= 1; i--)
        {
            int u = pos[i], mndfn = cur;
            for (auto v : g2[u])
            {
                if (dfn[v] == -1)
                    continue;
                find(v);
                if (dfn[v] < dfn[u])
                {
                    mndfn = std::min(mndfn, dfn[v]);
                }
                else
                {
                    mndfn = std::min(mndfn, dfn[sdm[mn[v]]]);
                }
            }
            sdm[u] = pos[mndfn];
            fa[u] = dfsfa[u];
            sdmg[sdm[u]].push_back(u);
            u = dfsfa[u];
            for (auto v : sdmg[u])
            {
                find(v);
                if (u == sdm[mn[v]])
                {
                    idm[v] = u;
                }
                else
                {
                    idm[v] = mn[v];
                }
            }
            sdmg[u].clear();
        }
        for (int i = 1; i < cur; i++)
        {
            int u = pos[i];
            if (idm[u] != sdm[u])
            {
                idm[u] = idm[idm[u]];
            }
        }
        for (int i = cur - 1; i >= 1; i--)
        {
            dom[pos[i]]++;
            dom[idm[pos[i]]] += dom[pos[i]];
        }
        dom[st]++;
    }
};