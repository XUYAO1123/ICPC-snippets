struct Trie
{
    int n, idx;
    std::vector<std::array<int, 2>> ch;
    Trie(int n)
    {
        this->n = n;
        idx = 0;
        ch.resize(31 * (n + 1));
    }
    void insert(int x)
    {
        int u = 0;
        for (int i = 30; i >= 0; i--)
        {
            int &v = ch[u][x >> i & 1];
            if (!v)
                v = ++idx;
            u = v;
        }
    }
    int query(int x)
    {
        int u = 0, res = 0;
        for (int i = 30; i >= 0; i--)
        {
            int v = x >> i & 1;
            if (ch[u][!v])
            {
                res += (1 << i);
                u = ch[u][!v];
            }
            else
                u = ch[u][v];
        }
        return res;
    }
};