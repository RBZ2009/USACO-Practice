#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <cstdlib>
using namespace std;
int main() {
    bool impossible;
    int T, n;
    long long ans;
    vector<long long> answers;
    answers = {};
    cin >> T;
    for (int t = 0; t < T; t++) {
        cin >> n;
        ans = 0;
        impossible = false;
        map<long long, queue<int>> map1, map2;
        vector<long long> d1(n,0);
        vector<long long> d2(n,0);
        vector<long long> a(n,0);
        vector<long long> b(n,0);
        vector<vector<long long>> d1_f;
        vector<vector<long long>> d2_f;
        
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        for (int i = 0; i < n; i++) {
            cin >> b[i];
        }
        if (a[0] != b[0] || a.back() != b.back()) {
            answers.push_back(-1);
            continue;
        }
        for (int i = 1; i < n; i++) {
            d1[i] = a[i] - a[i-1];
            map1[d1[i]].push(i);
            d2[i] = b[i] - b[i-1];
            map2[d2[i]].push(i);
            if ((d1[i] == 0) != (d2[i] == 0)) {
                impossible = true;
            }
        }
        if (impossible) {
            answers.push_back(-1);
            continue;
        }
        d1_f.push_back({});
        d2_f.push_back({});
        for (int i = 1; i < n; ++i) {
            if (d1[i] == 0) {
                d1_f.push_back({});
                d2_f.push_back({});
            } else {
                d1_f.back().push_back(d1[i]);
                d2_f.back().push_back(d2[i]);
            }
        }
        vector<vector<long long>> positive(d1_f.size(),vector<long long> {});
        for (int i = 0; i < (int)d1_f.size(); ++i) {
            vector<long long> pos1, pos2, neg1, neg2;

            for (long long x : d1_f[i]) {
                    if (x > 0) {
                        pos1.push_back(x);
                    } else { 
                        neg1.push_back(x);
                    }
                }

                for (long long x : d2_f[i]) {
                    if (x > 0) {
                        pos2.push_back(x);
                    } else {
                        neg2.push_back(x);
                    }
                }

                if (pos1 != pos2 || neg1 != neg2) {
                    impossible = true;
                    break;
                }
                positive[i] = pos1;
        }
        if (impossible) {
            answers.push_back(-1);
            continue;
        }
        for (int i = 0; i < (int)positive.size(); ++i) {
            for (long long x : positive[i]) {
                ans += abs(
                    (long long)map1[x].front() - map2[x].front()
                );

                map1[x].pop();
                map2[x].pop();
            }
        }
        answers.push_back(ans);
    }
    for (int i = 0; i < T; i++ ) {
        cout << answers[i] << '\n';
    }
    return 0;
}