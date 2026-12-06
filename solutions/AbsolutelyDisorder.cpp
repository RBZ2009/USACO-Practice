#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
int main() {
    long long n, m, i, j, p1, p2, ans1, ans2, ansf;
    ans1 = 0;
    ans2 = 0;
    ansf = 0;
    cin >> n >> m;
    if (n == 1) {
        cout << 0;
        return 0;
    }
    vector<long long> nums(m,0);
    for (i = 0; i < m; i++) {
        cin >> nums[i];
    }

    //尝试大先方案
    {
        vector<long long> weight(m,0);
        vector<int> bigsmall(m,0);
        for (i = 0; i < m; i++) {
            if (i % 2 == 0){
                bigsmall[i] = 1;
            } else {
                bigsmall[i] = -1;
            }
        }
        for (i = 0; i < n; i++) {
            if (i == 0 || i == n-1) {
                weight[i] += 1 * bigsmall[i];
            } else {
                weight[i] += 2 * bigsmall[i];
            }
        }
        for (i = m - 1; i >= m - n; i--) {
            if (i == m - 1 || i == m - n) {
                weight[i] += 1 * bigsmall[i];
            } else {
                weight[i] += 2 * bigsmall[i];
            }
        }
        sort(weight.begin(),weight.end());
        for (i = 0; i < m; i++) {
            ans1 += weight[i] * nums[i];
        };
    }
    //再尝试小方案
    {
        vector<long long> weight(m,0);
        vector<int> bigsmall(m,0);
        for (i = 0; i < m; i++) {
            if (i % 2 == 0){
                bigsmall[i] = -1;
            } else {
                bigsmall[i] = 1;
            }
        }
        for (i = 0; i < n; i++) {
            if (i == 0 || i == n-1) {
                weight[i] += 1 * bigsmall[i];
            } else {
                weight[i] += 2 * bigsmall[i];
            }
        }
        for (i = m - 1; i >= m - n; i--) {
            if (i == m - 1 || i == m - n) {
                weight[i] += 1 * bigsmall[i];
            } else {
                weight[i] += 2 * bigsmall[i];
            }
        }
        sort(weight.begin(),weight.end());
        for (i = 0; i < m; i++) {
            ans2 += weight[i] * nums[i];
        };
    }
    cout << max(ans1,ans2);
    return 0;
}