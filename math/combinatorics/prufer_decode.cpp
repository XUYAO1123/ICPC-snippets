auto prufer_decode = [&](std::vector<int> const &code)
{
    int n = code.size() + 2;
    std::vector<int> deg(n, 1);
    for (auto p : code)
        deg[p]++;
    int ptr = 0;
    while (deg[ptr] != 1)
        ptr++;
    int leaf = ptr;
    std::vector<PII> edges;
    for (auto u : code)
    {
        edges.emplace_back(leaf, u);
        if (--deg[u] == 1 && u < ptr)
        {
            leaf = u;
        }
        else
        {
            ptr++;
            while (deg[ptr] != 1)
                ptr++;
            leaf = ptr;
        }
    }
    edges.emplace_back(leaf, n - 1);
    return edges;
};