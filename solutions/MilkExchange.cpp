/*
可以把牛映射为图中节点，把传递关系映射为单向边
于是，可以发现这样的性质：
对于环，环内部是不会损失的，因为牛奶会循环传递
因为在本题中，牛奶只能传递给相邻点，所以只存在节点数为2的环或者整个图是一个大环
如果是大环，直接返回求和值
对于小环，每一个入环点就是一个损失点，每次会损失1（但是要注意有的时候会用光牛奶）
可以尝试找环，找到一个环就沿着环的入环点反向求和
*/
#include <iostream>
#include <vector>
#include <algorithm>
#define ll long long
using namespace std;
int main() {
    ll N,M;
    ll ans = 0;
    cin >> N >> M;
    vector<int> to(N+1,0);
    vector<int> l(N+1,0);
    vector<int> r(N+1,0);
    l[1] = N;
    r[1] = 2;
    r[N] = 1;
    l[N] = N-1;
    for (int i = 2; i <= N-1; i++) {
        l[i] = i-1;
        r[i] = i+1;
    }
    for (int i = 1; i <= N; i++) {
        char d;
        cin >> d;
        if (d == 'L') {
            to[i] = l[i];
        } else {
            to[i] = r[i];
        }
    }
    vector<ll> a(N+1,0);
    for (int i = 1; i <= N; i++) {
        cin >> a[i];
        ans += a[i];
    }
    if (N <= 2) {
    cout << ans << '\n';
    return 0;
    }
    for (int i = 1; i <= N; i++) {
        if (to[i] == r[i] && to[r[i]] == i) {
            //发现环，尝试从两个节点出发
            int u = i;
            ll sumin = 0;
            //往前查询尝试加和
            while (to[l[u]] == u) {
                u = l[u];
                sumin += a[u];
            }
            ans -= min(sumin,M);
            //用第二节点尝试向后找入口
            u = r[i];
            sumin = 0;
            while (to[r[u]] == u) {
                u = r[u];
                sumin += a[u];
            }
            ans -= min(sumin,M);
        }
    }
    cout << ans << '\n';
    return 0;
}