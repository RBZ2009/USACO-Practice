/*
二次差分后绝对值求和
*/
#include <iostream>
#include <vector>
#include <algorithm>
#define ll long long
using namespace std;
int main () {
    int N;
    cin >> N;
    vector<ll> num(N+1,0);
    vector<ll> d1(N+1,0);
    vector<ll> d2(N+1,0);
    ll ans = 0;
    for (int i = 1; i <= N; i++){
        cin >> num[i];
        d1[i] = num[i] - num[i-1];
        d2[i] = d1[i] - d1[i-1];
        ans += abs(d2[i]);
    }
    cout << ans << '\n';
}