for (int i = (1 << k) - 1; i < 1 << n;)
{
	// std::cout<<__builtin_popcount(i)<<endl;

	int _x = i & -i, _y = i + _x;
	i = ((i & ~_y) / _x >> 1) | _y;
}