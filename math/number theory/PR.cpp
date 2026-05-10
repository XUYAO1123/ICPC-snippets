i64 f(i64 x, i64 c, i64 n)
{
    return ((__int128)x * x + c) % n;
}
i64 PR(i64 x)
{
    i64 s = 0, t = 0, c = (i64)rand() % (x - 1) + 1;
    i64 val = 1;
    for (int goal = 1;; goal <<= 1, s = t, val = 1)
    {
        for (int step = 1; step <= goal; step++)
        {
            t = f(t, c, x);
            val = (__int128)val * abs(t - s) % x;
            if (step % 127 == 0)
            {
                i64 d = __gcd(val, x);
                if (d > 1)
                    return d;
            }
        }
        i64 d = __gcd(val, x);
        if (d > 1)
            return d;
    }
}