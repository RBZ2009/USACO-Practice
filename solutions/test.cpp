#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    long long m,n,ans;
    cin >> m >> n;
    vector<long long> a(m,0);
    vector<long long> b(n,0);
    for (long long i = 0; i < m; i++) {
        cin >> a[i];
    }
    for (long long i = 0; i < n; i++) {
        cin >> b[i];
    }
    sort(a.begin(),a.end());
    ans = 0;
    for (long long score : b) {
        long long l,r,mid;
        l = -1;
        r = m;
        while (l + 1!= r) {
            mid = (l + r) / 2;
            if (a[mid] >= score) {
                r = mid;
            } else {
                l = mid;
            }
        }
        if (l == -1) {
            ans += a[0] - score;
            continue;
        } else {
            if (r == m) {
                ans += score - a[m - 1];
                continue;
            }
        }
        ans += min(a[r] - score, score - a[l]);
    }
    cout << ans;
    return 0;
}