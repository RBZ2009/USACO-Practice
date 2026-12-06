#include <iostream>
#include <vector>
#include <cmath>
//使用区间dp
using namespace std;
int main () {
    int T,N,K;
    cin >> T;
    vector<bool> ans(T+1,false);
    for (int t = 1; t <= T; t++) {
        cin >> N >> K;
        vector<int> nums(N+1,0);//存储目标数列
        vector<vector<int>> dp(N+1,vector<int> (N+1,100000000));//dp[l][r]表示打印l到r区间所需要的最少print语句数量
        for (int i = 1; i <= N; i++) {
            cin >> nums[i];
        }
        //打印自己需要一个print
        for (int l = 1; l <= N; l++) {
            dp[l][l] = 1;
        }
        //从小到达计算长度，直到覆盖全数组
        for (int L = 2; L <= N; L++) {
            int l,r,k;
            //k是分割位置，包含在左侧数组内，不包含在右侧数组内
            //枚举l
            for (l = 1; l + L - 1 <= N; l++) {
                r = l + L - 1;
                //考虑两种情况，拼接与重复
                //考虑拼接，枚举分割点k
                for (k = 1; k < r; k++) {
                    dp[l][r] = min(dp[l][r],dp[l][k] + dp[k+1][r]);
                }
                //考虑重复，枚举重复子数组长度
                for (int len = 1; len <= L/2; len++) {
                    if (L%len != 0) {continue;}
                    //错位判断是否重复
                    if (equal(nums.begin() + l, nums.begin() + r - len + 1, nums.begin() + l + len)) {
                        dp[l][r] = min(dp[l][r], dp[l][l+len - 1]);
                    }
                }
            }
        }
        ans[t] = dp[1][N] <= K;

    }
    for (int t = 1; t <= T; t++) {
        if (ans[t]) {
            cout << "YES";
        } else {
            cout << "NO";
        }
        cout << '\n';
    }
    return 0;
}