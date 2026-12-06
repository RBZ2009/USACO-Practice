/*
由于把一个数+K不会改变其对K的余数，所以可以先把所有数字按照对K余数进行分组，一共K组
每一组中，维护一个变量next_free，表示下一个可用位置，遍历group里面的元素，如果大于next_free，说明当前数字走在来空闲位置的右边，一定可以直接放置，此时因为数组是升序的，所以next_free可以直接跳过小于当前数字的值，更新next_free到当前值加一

为了解决K为负数的问题，当K为负数时，直接把整个数据进行镜像翻转，然后把K取为正数
*/
#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#define ll long long
using namespace std;
int main () {
    int T;
    cin >> T;
    vector<ll> ans(T,0LL);
    for (int t = 0; t < T; t++) {
        int N, K;
        cin >> N >> K;
        bool mirror = false;
        if (K < 0) {mirror = true; K = -K;}
        vector<vector<ll>> q(K, vector<ll> {});
        vector<ll> tq(K, 0LL); // 记一下每个组里面的总数，这样处理的时候发现了足够多以后直接跳过后续
        for (int i = 1; i <= N; i++) {
            ll a;
            cin >> a;
            if (mirror) {a = 1000000LL - a;}
            q[1LL * a % K].push_back(a/K);
            tq[1LL * a % K]++;
        }
        for (int r = 0; r < K; r++) {
            vector<ll> group = q[r];
            if (group.empty()) {continue;}
            sort(group.begin(),group.end());
            ll next_free = group[0];
            for (ll x : group) {
                if (x >= next_free) {
                    //直接放置x，更新next_free到x后面一个位置
                    next_free = x + 1;
                } else {
                    ans[t] += next_free - x;
                    next_free++;
                }
            }
        }
    }
    for (ll a : ans) {
        cout << a << '\n';
    }
    return 0;
}
