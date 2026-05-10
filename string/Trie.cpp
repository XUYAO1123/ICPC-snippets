struct Trie
{
    std::vector<std::array<int, 63>> ch;
    std::vector<int> cnt;
    int maxlen, idx;
    std::map<char, int> mp;
    Trie(int n)
    {
        init(n);
    }
    void init(int n)
    {
        maxlen = n;
        idx = 0;
        cnt.assign(n + 1, 0);
        ch.resize(n + 1);
        int id = 0;
        for (char c = 'a'; c <= 'z'; c++)
            mp[c] = ++id;
        for (char c = 'A'; c <= 'Z'; c++)
            mp[c] = ++id;
        for (char c = '0'; c <= '9'; c++)
            mp[c] = ++id;
    }
    void insert(std::string s)
    {
        int u = 0;
        for (int i = 0; i < s.size(); i++)
        {
            int v = mp[s[i]];
            if (!ch[u][v])
                ch[u][v] = ++idx;
            u = ch[u][v];
        }
        cnt[u]++;
    }
    int query(std::string s)
    {
        int u = 0;
        for (int i = 0; i < s.size(); i++)
        {
            int v = mp[s[i]];
            if (!ch[u][v])
                return 0;
            u = ch[u][v];
        }
        return cnt[u];
    }
};