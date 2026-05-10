// x或x的后继
int l, r, ans = r;
while (l <= r)
{
    int mid = (l + r) / 2;
    if (check(mid))
    {
        r = mid - 1;
        ans = mid;
    }
    else
        l = mid + 1;
}
// x或x的后继前驱
int l, r, ans = l;
while (l <= r)
{
    int mid = (l + r) / 2;
    if (check(mid))
    {
        l = mid + 1;
        ans = mid;
    }
    else
        r = mid - 1;
}

while (abs(r - l) > eps)
{
    long double mid = (l + r) / 2;
    if (mid * mid * mid > n)
        r = mid;
    else
        l = mid;
}

while (r - l > 2)
{
    int mid1 = (l * 2 + r) / 3, mid2 = (l + r * 2) / 3;
    if (cal(mid1) < cal(mid2))
        r = mid2;
    else
        l = mid1;
}

while (r - l > eps)
{
    long double mid1 = (l * 2 + r) / 3, mid2 = (l + r * 2) / 3;
    if (cal(mid1) > cal(mid2))
        r = mid2;
    else
        l = mid1;
}