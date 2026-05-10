void solve()
{
    int a, b = 0, m;
    std::cin >> a >> m;
    a %= m;
    int phi = euler(m);
    char c = std::cin.get();
    while (!isdigit(c))
        c = std::cin.get();
    bool flag = false;
    while (isdigit(c))
    {
        b = b * 10 + (c - '0');
        c = std::cin.get();
        if (b >= phi)
            b %= phi, flag = true;
    }
    if (flag)
        b += phi;
    int ans = power(a, b, m);
    std::cout << ans << '\n';
}