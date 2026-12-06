/*
一个农场能够被访问的前提是S+t <= c
所以 可以算出每个农场能被访问的最大S，也就是S <= c[i] - t[i]
这样可以构建一个数组Vcan，Vcan[s]表示在s点起能够访问的农场数，对于每一个农场，从其S向前更新
鉴于需要大量更改数组，可以使用一个差分，数组的第一项就是农场总数N（因为最早起肯定能访问所有农场）。
对于每一个农场，对于dVcan【s+1】进行-1操作（因为过了s就会少一个农场）
更新完差分数组以后累计求出原数组就初始化完成了，之后的Q此查询时间复杂度均为O（1）
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    int N,Q;
    cin >> N >> Q;
    vector<int> c(N+1,0);
    vector<int> t(N+1,0);
    vector<int> Vcan(1000001,0);
    vector<int> dVcan(1000001,0);
    dVcan[1] = N;
    for (int n = 1; n <= N; n++) {
        cin >> c[n];
    }
    for (int n = 1; n <= N; n++) {
        cin >> t[n];
    }
    for (int i = 1; i <= N; i++) {
        int Smax = c[i] - t[i];
        if (Smax <= 1) {
            dVcan[1]--;
            continue;
        }
        if (Smax >= 1)
        dVcan[Smax]--;
    }
    for (int i = 1; i <= 1000000; i++) {
        Vcan[i] = Vcan[i-1]+dVcan[i];
    }
    vector<bool> ans = {};
    for (int q = 1; q <= Q; q++) {
        int V,S;
        cin >> V >> S;
        ans.push_back(Vcan[S] >= V);
    }
    for (int q = 0; q < Q; q++) {
        if (ans[q]) {
            cout << "YES";
        } else {
            cout << "NO";
        }
        cout << '\n';
    }
    return 0;
}