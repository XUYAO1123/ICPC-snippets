int extend_gcd(int a, int b, int &x, int &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return a;
    }
    int d = extend_gcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
int getinv(int a, int p)
{
    int x, y;
    int d = extend_gcd(a, p, x, y);
    return d == 1 ? (x % p + p) % p : -1;
}