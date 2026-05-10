int intersection(int a, int b, int c, int d)
{
    vector<int> t = {lca(a, c), lca(a, d), lca(b, c), lca(b, d)};
    sort(t.begin(), t.end(), [&](int x, int y)
         { return dep[x] < dep[y]; });
    int a1 = lca(a, b), a2 = lca(c, d);
    if (dep[t[0]] < std::min(dep[a1], dep[a2]) || dep[t[2]] < std::max(dep[a1], dep[a2]))
    {
        return 0;
    }
    return dist(t[2], t[3]) + 1;
}

int intersection(int a, int b, int c, int d)
{
    vector<int> t = {lca(a, c), lca(a, d), lca(b, c), lca(b, d)};
    sort(t.begin(), t.end(), [&](int x, int y)
         { return dep[x] < dep[y]; });
    if (t[2] != t[3])
        return dist(t[2], t[3]) + 1;
    if (dep[t[3]] < dep[lca(a, b)] || dep[t[3]] < dep[lca(c, d)])
        return 0;
    return 1;
}