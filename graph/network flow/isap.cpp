template <class T>
struct MaxFlow
{
    struct _Edge
    {
        int to;
        T cap;
        _Edge(int to, T cap) : to(to), cap(cap) {}
    };
    int n;
    std::vector<_Edge> e;
    std::vector<std::vector<int>> g;
    std::vector<int> cur, dep, pre, gap;
    MaxFlow(int n) { init(n); }
    void init(int n)
    {
        this->n = n;
        e.clear();
        g.assign(n, {});
        cur.resize(n);
        dep.resize(n);
        pre.resize(n);
        gap.resize(n + 2);
    }
    void add(int u, int v, T c)
    {
        g[u].push_back(e.size());
        e.emplace_back(v, c);
        g[v].push_back(e.size());
        e.emplace_back(u, 0);
    }
    void bfs(int t)
    {
        dep.assign(n, -1);
        gap.assign(n, 0);
        std::queue<int> q;
        dep[t] = 0;
        q.push(t);
        while (q.size())
        {
            auto u = q.front();
            q.pop();
            gap[dep[u]]++;
            for (auto i : g[u])
            {
                auto [v, c] = e[i];
                if (dep[v] == -1)
                {
                    dep[v] = dep[u] + 1;
                    q.push(v);
                }
            }
        }
    }
    T augment(int s, int t)
    {
        int v = t;
        T f = std::numeric_limits<T>::max();
        while (v != s)
        {
            int i = pre[v];
            auto [to, c] = e[i];
            if (c < f)
                f = c;
            v = e[i ^ 1].to;
        }
        v = t;
        while (v != s)
        {
            int i = pre[v];
            auto [to, c] = e[i];
            e[i].cap -= f;
            e[i ^ 1].cap += f;
            v = e[i ^ 1].to;
        }
        return f;
    }
    T flow(int s, int t)
    {
        bfs(t);
        if (dep[s] == -1)
            return T();
        T ans = 0;
        int u = s;
        cur.assign(n, 0);
        while (dep[s] < n)
        {
            if (u == t)
            {
                ans += augment(s, t);
                u = s;
            }
            bool ok = false;
            for (int &i = cur[u]; i < g[u].size(); i++)
            {
                auto j = g[u][i];
                auto [v, c] = e[j];
                if (c > 0 && dep[v] + 1 == dep[u])
                {
                    ok = true;
                    pre[v] = j;
                    u = v;
                    break;
                }
            }
            if (!ok)
            {
                gap[dep[u]]--;
                if (gap[dep[u]] == 0)
                    break;
                int mindep = n;
                for (auto i : g[u])
                {
                    auto [v, c] = e[i];
                    if (c > 0 && dep[v] < mindep)
                        mindep = dep[v];
                }
                dep[u] = mindep + 1;
                gap[dep[u]]++;
                cur[u] = 0;
                if (u != s)
                    u = e[pre[u] ^ 1].to;
            }
        }
        return ans;
    }
    struct Edge
    {
        int from, to;
        T cap, flow;
    };
    std::vector<Edge> edges()
    {
        std::vector<Edge> a;
        for (int i = 0; i < e.size(); i += 2)
        {
            Edge elem;
            elem.from = e[i + 1].to;
            elem.to = e[i].to;
            elem.cap = e[i].cap + e[i + 1].cap;
            elem.flow = e[i + 1].cap;
            a.push_back(elem);
        }
        return a;
    }
};