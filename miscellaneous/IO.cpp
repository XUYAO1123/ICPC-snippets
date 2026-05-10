std::cout << setw(10) << setfill('*') << 10 << endl;

std::cout << bitset<sizeof n>(n) << std::endl; // 2进制
std::cout << std::dec << n << std::endl;       // 10进制
std::cout << std::hex << n << std::endl;       // 16进制
std::cout << std::oct << n << std::endl;       // 8进制

string s;
getline(cin, s);
stringstream ss;
ss << s;
while (ss >> s)
{
    auto ans = stoll(s);
    std::cout << ans << std::endl;
}

char buf[1 << 21], *p1 = buf, *p2 = buf;
int getc()
{
    return p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 21, stdin), p1 == p2) ? EOF : *p1++;
}
template <typename T>
void Cin(T &a)
{
    T ans = 0;
    bool f = 0;
    char c = getc();
    for (; !isdigit(c); c = getc())
    {
        if (c == '-')
            f = 1;
    }
    for (; isdigit(c); c = getc())
    {
        ans = ans * 10 + c - '0';
    }
    a = f ? -ans : ans;
}
template <typename T, typename... Args>
void Cin(T &a, Args &...args)
{
    Cin(a), Cin(args...);
}
template <typename T>
void write(T x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x > 9)
        write(x / 10);
    putchar(x % 10 + '0');
}

using i128 = __int128;
std::ostream &operator<<(std::ostream &os, i128 n)
{
    std::string s;
    while (n)
    {
        s += '0' + n % 10;
        n /= 10;
    }
    std::reverse(s.begin(), s.end());
    return os << s;
}