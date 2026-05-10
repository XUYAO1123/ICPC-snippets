sort(all.begin(), all.end());
all.erase(unique(all.begin(), all.end()), all.end());
auto get = [&](int x)
{
    return lower_bound(all.begin(), all.end(), x) - all.begin();
};