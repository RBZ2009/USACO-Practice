/*
显然一定需要吃的糖果是a本身直接大于x的情况，所以先把这些吃掉
然后再看有哪些相邻糖果仍然不符合要求，用一个数组表示每个相邻和与目标的差（非负）
扫描每一个a，如果两边间隔都大于0，直接减少到一组为0（此时另外一组可能不为0）
上一轮扫描完成以后想要再降就只能吃一个糖果降一次了，此时直接把剩余加和即可
*/
#include <iostream>
#include <vector>
#include <algorithm>
#define ll long long
using namespace std;
int main () {
    int n,x;
    cin >> n >> x;
    vector<ll> a(n,0);
    vector<ll> gap(n-1,0);
    ll count = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] > x) {
            count += a[i] - x;
            a[i] = x;
        }
        if (i == 0) {continue;}
        gap[i-1] = max(a[i] + a[i-1] - x, 0LL);
    }
    for (int i = 1; i < n - 1; i++) {
        if (gap[i-1] != 0 && gap[i] != 0) {
            ll eat = min (gap[i-1], gap[i]);
            count += eat;
            gap[i-1] -= eat;
            gap[i] -= eat;
        }
    }
    for (ll g : gap) {
        count += g;
    }
    cout << count << '\n';
    return 0;
}