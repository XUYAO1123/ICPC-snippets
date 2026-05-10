auto prufer_code = [&](std::vector<std::vector<int>> const &adj, std::vector<int> const &parent)
{
    int n = parent.size();
    int ptr = -1;
    std::vector<int> deg(n);
    for (int i = 0; i < n; i++)
    {
        deg[i] = adj[i].size();
        if (deg[i] == 1 && ptr == -1)
            ptr = i;
    }
    std::vector<int> code(n - 2);
    int leaf = ptr;
    for (int i = 0; i < n - 2; i++)
    {
        int nxt = parent[leaf];
        code[i] = nxt;
        if (--deg[nxt] == 1 && nxt < ptr)
        {
            leaf = nxt;
        }
        else
        {
            ptr++;
            while (deg[ptr] != 1)
                ptr++;
            leaf = ptr;
        }
    }
    return code;
};