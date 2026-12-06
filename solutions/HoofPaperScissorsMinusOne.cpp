#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <bitset>
#include <algorithm>
using namespace std;
int main() {
    long long N,M;
    cin >> N >> M;
    map<long long, bitset<3001>> canwin;
    vector<long long> ans;
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= i; j++) {
            char result;
            cin >> result;
            if (result == 'W') {
                canwin[j].set(i);
            } else {
                if (result == 'L') {
                    canwin[i].set(j);
                }
            }
        }
    }
    for (int i = 0; i < M; i++) {
        long long p1,p2;
        bitset<3001> canwin_p1,canwin_p2,canwin_both;
        cin >> p1 >> p2;
        canwin_p1 = canwin[p1];
        canwin_p2 = canwin[p2];
        canwin_both = canwin_p1 & canwin_p2;
        long long k = canwin_both.count();
        ans.push_back(N*N - (N - k)*(N - k));
    }
    for (int i = 0; i < M; i++) {
        cout << ans[i] << '\n';
    }

    return 0;
}