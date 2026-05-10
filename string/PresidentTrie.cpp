/*
给定一个非负整数序列 $\{a\}$，初始长度为 $N$。

有 $M$ 个操作，有以下两种操作类型：

1. `A x`：添加操作，表示在序列末尾添加一个数 $x$，序列的长度 $N$ 加 $1$。
2. `Q l r x`：询问操作，你需要找到一个位置 $p$，满足 $l \le p \le r$，使得：$a[p] \oplus a[p+1] \oplus ... \oplus a[N] \oplus x$ 最大，输出最大值。

*/

struct PresidentTrie
{
    int n, idx;
    std::vector<std::array<int, 2>> ch;
    std::vector<int> root, val;
    PresidentTrie(int n)
    {
        this->n = n;
        idx = 0;
        ch.resize(31 * (n + 1));
        root.resize(n + 1);
        val.resize(31 * (n + 1));
    }
    void insert(int now, int lst, int v)
    {
        for (int i = 30; i >= 0; i--)
        {
            val[now] = val[lst] + 1;
            if (v >> i & 1)
            {
                if (!ch[now][1])
                    ch[now][1] = ++idx;
                ch[now][0] = ch[lst][0];
                now = ch[now][1];
                lst = ch[lst][1];
            }
            else
            {
                if (!ch[now][0])
                    ch[now][0] = ++idx;
                ch[now][1] = ch[lst][1];
                now = ch[now][0];
                lst = ch[lst][0];
            }
        }
        val[now] = val[lst] + 1;
    }
    void insert(int ver, int v)
    {
        root[ver] = ++idx;
        insert(root[ver], root[ver - 1], v);
    }
    int iquery(int np, int op, int v)
    {
        int ret = 0;
        for (int i = 30; i >= 0; i--)
        {
            int t = v >> i & 1;
            if (val[ch[np][!t]] - val[ch[op][!t]])
            {
                ret += 1 << i;
                np = ch[np][!t];
                op = ch[op][!t];
            }
            else
            {
                np = ch[np][t];
                op = ch[op][t];
            }
        }
        return ret;
    }
    int query(int nver, int over, int v)
    {
        return iquery(root[nver], root[over], v);
    }
};