#include <iostream>
#include <vector>
using namespace std;
int main() {
    long long N, num, ans;
    cin >> N;
    vector<long long> p(N,0);
    vector<long long> t(N,0);
    vector<long long> diff1(N + 1,0);
    vector<long long> diff2(N + 1,0);
    
    for (int i = 0; i < N; i++) {
        cin >> p[i];
    }
    for (int i = 0; i < N; i++) {
        cin >> t[i];
    }
    diff1[0] = t[0];
    diff2[0] = p[0];
    for (int i = 1; i <= N; i++) {
        diff1[i] = t[i] - t[i-1];
        diff2[i] = p[i] - p[i-1];
    }
    ans = 0;
    for (int i = 0; i < N+1; i++) {
        if (diff2[i] > diff1[i]) {
            ans += diff2[i] - diff1[i];
        }
    }
    cout << ans;
    return 0;
}