#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;
struct coin {
    int m;
    int v;
    double xjb;
};
int main() {
    int N,T;
    cin >> N >> T;
    vector<coin> coins(N+1);
    for (int i = 1; i <= N; i++) {
        cin >> coins[i].m >> coins[i].v;
        coins[i].xjb = ((double) coins[i].v) / coins[i].m;
    }
    sort(coins.begin() + 1,coins.end(),[](coin c1, coin c2) {return c1.xjb > c2.xjb;});
    double ans = 0.00;
    int cfront = 1;
    while (cfront <= N) {
        coin this_coin = coins[cfront];
        if (this_coin.m < T) {
            ans += this_coin.v;
            T -= this_coin.m;
            cfront++;
        } else {
            ans += this_coin.xjb * T;
            T = 0;
            cfront++;
            break;
        }
    }
    cout << fixed << setprecision(2);
    cout << ans << '\n';
    return 0;
}