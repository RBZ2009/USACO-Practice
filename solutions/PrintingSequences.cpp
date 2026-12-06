#include <iostream>
#include <vector>
using namespace std;
int main() {
    int T;
    cin >> T;
    vector<bool> ans; 
    for (int t = 0; t < T; t++) {
        long long N,K;
        cin >> N >> K;
        vector<int> a(N,0);
        for (int i = 0; i < N; i++) {
            cin >> a[i];
        }
        vector<vector<int>> dp(N,vector<int>(N,1000));
        for (int i = 0; i < N; i++) {
            dp[i][i] = 1;
        }
        for (int length = 1; length <= N; length++) {
            for (int i = 0; i <= N - length; i++) {
                long long l,r;
                l = i;
                r = i + length - 1;
                //尝试拼接
                for (int mid = i+1; mid <= r; mid++) {
                    dp[l][r] = min(dp[l][r], dp[l][mid - 1] + dp[mid][r]);
                }
                //尝试重复
                for (int len = 1; len <= length / 2; len++) {
                    if (length % len != 0) {
                        continue;
                    }
                    bool valid = true;
                    for (int q = l; q < l+len; q++) {
                        for (int j = 0; j < length / len; j++) {
                            if (a[q] != a[q + j * len]) {
                                valid = false;
                                break;
                            }
                        }
                        if (! valid) {
                            break;
                        }
                    }
                    if (! valid) {
                        continue;
                    }
                    dp[l][r] = min(dp[l][r], dp[l][l+len-1]);
                }
            }
        }
        if (dp[0][N-1] <= K) {
            ans.push_back(true);
        } else {
            ans.push_back(false);
        }
    }
    for (int i = 0; i < T; i++) {
        if (ans[i]) {
            cout << "YES"<< '\n';
        } else {
            cout << "NO" << '\n';
        }
    }
    return 0;
}