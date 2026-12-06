//用前缀和记录花的数量，枚举区间，算平均，找花，找到了直接跳到下一个照片，复杂度O（N^3)

#include <iostream>
#include <vector>
using namespace std;
int main() {
    int N;
    cin >> N;
    vector<long long> p(N+1,0);
    vector<long long> presum(N+1,0);
    long long ans=0;
    for (int n = 1; n <= N; n++) {
        cin >> p[n];
        presum[n] = p[n] + presum[n-1];
    }
    //枚举区间
    for (int i = 1; i <= N; i++) {
        for (int j = i; j <= N; j++) {
            //算区间平均
            //如果平均不是整数直接跳过
            if ((presum[j] - presum[i-1]) % (j-i+1) != 0) {
                continue;
            }
            long long avg = (presum[j] - presum[i-1]) / (j-i+1);
            //对于区间里面的每一个花进行比较,找到一个就直接跳过
            for (int x = i; x <= j; x++) {
                if (p[x] == avg) {ans += 1; break;}
            }
        }
    }
    cout << ans;
}