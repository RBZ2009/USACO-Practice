/*
使用区间dp
从小区间开始计算，计算区间所需的最小操作次数
对于每一个区间：
1.由两个更小的区间组成（不用考虑多个的情况，因为多个区间一定是计算过的两个区间的包含），此时dp[l][r] = dp[l][m] + dp[m+1][r]
2.由一个单元重复组成，枚举重复单元长度即可，用错位比较法
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main () {
    int T;
    cin >> T;
    vector<bool> ans(T,false);
    for (int t = 0; t < T; t++) {
        int N, K;
        cin >> N >> K;
        vector<int> a(N,0);
        for (int n = 0; n < N; n++) {
            cin >> a[n];
        }
        //对于每一个长度的区间进行dp
        vector<vector<int>> dp(N,vector<int> (N,10000000)); // 初始化为一个大数，方便后续比较更新
        for (int i = 0; i < N; i++) {
            dp[i][i] = 1; //打印长度为1的需要1次
        }
        for (int len = 2; len <= N; len++) {
            //枚举左端点
            for (int l = 0; l <= N - len; l++) {
                int r = l + len - 1;
                //尝试更小区间组成，枚举分割点，分割点囊括在左边
                for (int m = l; m < r; m++) {
                    dp[l][r] = min(dp[l][r], dp[l][m] + dp[m+1][r]);
                }
                //尝试由重复组成，枚举循环节长度d，长度必须能被len整除
                for (int d = 1; d <= len /2; d++) {
                    if (len % d != 0) {continue;}
                    if (equal(a.begin() + l, a.begin() + r - d + 1, a.begin() + l + d)) {dp[l][r] = min (dp[l][r], dp[l][l + d - 1]);}
                }
            }
        }
        ans[t] = dp[0][N-1] <= K;
    }
    for (bool r : ans) {
        if (r) {
            cout << "YES";
        } else {
            cout << "NO";
        }
        cout << '\n';
    }
    return 0;
}