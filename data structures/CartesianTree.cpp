struct CartesianTree
{
    struct node
    {
        int key;
        int l, r, p;
        int pri;
    };
    int n;
    vector<node> tr;
    CartesianTree(std::vector<PII> &v)
    {
        // sort(v.begin(),v.end());
        n = v.size();
        tr.resize(v.size() + 1);
        tr[0].l = tr[0].r = tr[0].p = 0;
        tr[0].pri = numeric_limits<int>::lowest();
        stack<int> stk;
        stk.push(0);
        for (int i = 0; i < v.size(); i++)
        {
            int pos = stk.top();
            while (stk.size() && tr[pos].pri > v[i].second)
            {
                pos = tr[pos].p;
                stk.pop();
            }
            int now = i + 1;
            tr[now].l = tr[pos].r;
            tr[tr[now].l].p = now;
            tr[pos].r = now;
            tr[now].p = pos;
            tr[now].key = v[i].first;
            tr[now].pri = v[i].second;
            stk.push(now);
        }
    }
};