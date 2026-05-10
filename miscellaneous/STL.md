### STL

#### iterator

```c++
T::iterator it;
T::reverse_iterator it; 
```

#### tuple

```c++
tuple<T1,T2,T3> e={v1,v2,v3};
get<index>(obj)
```

#### vector

```c++
resize(n) 
resize(n,val) 
assign(n,val) 
```

#### stack

```c++
size() / empty()
push(x)
top()
pop()
```

#### queue

```c++
size() / empty()
push(x)
front() / back() 
pop() 
queue<int> q;q = queue<int>();
```

#### deque

```c++
size() / empty() / clear()
push_front(x) / push_back(x)
pop_front(x) / pop_back(x)
front() / back()
begin() / end()
[]
```

#### priority\_queue

```c++
push(x); 
top(); 
pop(); 
struct Node {
    friend bool operator<(const node &a,const node &b){}
	bool operator<(const node &t)const{}
};
struct cmp{
	bool operator()(const node &a,const node &b){}
};
priority_queue<node,vector<node>,cmp> heap;
```

#### string

```c++
size() / empty() / clear()
S.substr(start,len)
find(x) / rfind(x);
string::npos
```

#### set、multiset

```c++
size() / empty() / clear()
begin() / end()
insert(x);
find(x) / rfind(x); 
count(x);
contains(x); //C++20
lower_cound(x);
upper_cound(x);
auto it = s.find(x);
prev(it) / next(it);
pre(it, 2) / next(it, 2); 
erase(x);
```

#### map、multimap

```c++
size() / empty() / clear()
begin() / end()
[] //!multimap
count(x);
lower_cound(x);
upper_cound(x);
```

#### bitset

```c++
bitset<32> s;std::cin >> s;

string S; cin >> S;
bitset<32> B (S);

int x; cin >> x;
bitset<32> B1 (x);
bitset<32> B2 = x;

[]
set(x) //将第x位置1，x省略全部位置1
reset(x) //将第x位置0，x省略全部位置0
flip(x) //将第x位取反，x省略全部位取反
to_ullong() //重转换为ULL类型
to_string() //重转换为string类型
count() //返回1的个数
any() //判断是否至少有一个1
none() //判断是否全为0

```

#### 哈希系列 unordered

```c++
struct custom_hash{
    static uint64_t hash(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t SEED = chrono::steady_clock::now().time_since_epoch().count();
        return hash(x + SEED);
    }
    size_t operator()(pair<uint64_t, uint64_t> x) const {
        static const uint64_t SEED = chrono::steady_clock::now().time_since_epoch().count();
        return hash(x.first + SEED) ^ (hash(x.second + SEED) >> 1);
    }
};
unordered_map<int,int,custom_hash> safe_map;
```

#### pb_ds

```c++
#include <bits/extc++.h>
#include <ext/pb_ds/assoc_container.hpp>
template<class S, class T> using omap = __gnu_pbds::gp_hash_table<S, T, myhash>;
template<class S, class T> using umap = unordered_map<S, T, myhash>;
```