i64 exgcd(i64 a, i64 b, i64 &x, i64 &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return a;
    }
    i64 d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
i64 congruence(i64 a, i64 b, i64 c)
{
    i64 x, y;
    auto d = exgcd(a, b, x, y);
    if (c % d != 0)
        return -1;
    a /= d;
    b /= d;
    c /= d;
    return (c * x % b + b) % b;
}