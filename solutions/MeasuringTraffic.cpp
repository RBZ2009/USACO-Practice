#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;
struct road {
    string type;
    long long lb;
    long long ub;
    road(string this_type, long long this_lb, long long this_ub) {
        type = this_type;
        lb = this_lb;
        ub = this_ub;
    }
};
int main() {
    long long N;
    cin >> N;
    vector<road> rs;
    for (int i = 0; i < N; i++) {
        string type;
        long long lb,ub;
        cin >> type >> lb >> ub;
        rs.push_back(road(type,lb,ub));
    }
    //从后向前传播计算初始区间
    long long lb,ub;
    lb = 0;
    ub = 1000;
    for (int i = N-1; i >= 0; i--) {
        road tr = rs[i];
        if (tr.type == "on") {
            lb = max(0LL,lb - tr.ub);
            ub = min(1000LL, ub - tr.lb);
        } else {
            if (tr.type == "off") {
                lb = max(0LL, lb + tr.lb);
                ub = min(1000LL, ub + tr.ub);
            } else {
                lb = max(lb, tr.lb);
                ub = min(ub, tr.ub);
            }
        }
    }
    cout << lb << ' ' <<  ub << '\n';
    lb = 0;
    ub = 1000;
    for (int i = 0; i < N; i++) {
        road tr = rs[i];
        if (tr.type == "on") {
            lb = max(0LL,lb + tr.lb);
            ub = min(1000LL, ub + tr.ub);
        } else {
            if (tr.type == "off") {
                lb = max(0LL, lb - tr.ub);
                ub = min(1000LL, ub - tr.lb);
            } else {
                lb = max(lb, tr.lb);
                ub = min(ub, tr.ub);
            }
        }
    }
    cout << lb << ' ' << ub;
    return 0;
}
