// 返回x二进制下含1的数量
cout << __builtin_popcount(x);

// 返回x二进制下最后一个1的位置（从1开始计算）
cout << __builtin_ffs(x);

// 返回x二进制下后导0的个数
cout << __builtin_ctz(x);

// 返回x二进制下前导0的个数
cout << __builtin_clz(x);

// 返回x二进制下第一个1的位置
cout << 31 - __builtin_clz(x);
cout << 63 - __builtin_clzll(x);
