#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <set>
#include <map>
#include <algorithm>
using namespace std;
struct State{
    vector<long long> V;
    vector<long long> pV;
    string operation;
    State(vector<long long> Vi, vector<long long> pVi, string operationi) {
        V = Vi;
        pV = pVi;
        operation = operationi;
    }
};
queue<State> dn; // 记录发现还没处理的节点
map<vector<long long>, State> pn; //记录已经处理过的节点
vector<long long> a(4,0L); // 杯子最大容量
vector<long long> iv(4,0L); // 当前水量
vector<long long> target(4,0L); //目标状态
string op;
vector<string> ans;
vector<long long> pwater(const vector<long long>& cv, int operation, int x, int y = 0) {
    vector<long long> final(4,0L);
    long long t;
    if (operation == 1) {
        t = min(cv[x], a[y] - cv[y]);
        final = cv;
        final[x] = cv[x] - t;
        final[y] = cv[y] + t;
        return final;
    } else {
        if (operation == 2) {
            final = cv;
            final[x] = 0;
            return final;
        }
    }
}
int main() {
    ans = {};
    for (int i = 0; i < 4; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < 4; i++) {
        cin >> iv[i];
    }
    for (int i = 0; i < 4; i++) {
        cin >> target[i];
    }
    //广度优先搜索所有可能的杯子状态并记录上一步的操作
    State start(iv, {}, "No");
    dn.push(start);
    pn.emplace(iv, start);
    bool found = false;
    while (dn.size() != 0) {
        State cs = dn.front();
        dn.pop();
        //处理达到目标的情况
        if (cs.V == target) {
            found = true;
            while (cs.operation != "No") {
                ans.push_back(cs.operation);
                cs = pn.at(cs.pV);
            }
            reverse(ans.begin(), ans.end());
            break;
        }
        //发现新节点
        //枚举倒水的情况
        for (int x = 0; x < 4; x++) {
            for (int y = 0; y < 4; y++) {
                //跳过x和y相等的情况
                if (x == y) {
                    continue;
                }
                op = string("1 ") + to_string(x + 1) + " " + to_string(y + 1);
                auto nextV = pwater(cs.V, 1, x, y);
                if (nextV != cs.V && !pn.count(nextV)) {
                    State next(nextV, cs.V, op);
                    pn.emplace(nextV, next);
                    dn.push(next);
                }
            }
        }
        for (int x = 0; x < 4; x++) {
            auto nextV = pwater(cs.V, 2, x);
            string op = string("2 ") + to_string(x + 1);

            if (nextV != cs.V && !pn.count(nextV)) {
                State next(nextV, cs.V, op);
                pn.emplace(nextV, next);
                dn.push(next);
            }
        }

    }
    if (!found || ans.size() > 10000) {
        cout << "No\n";
    } else {
        cout << "Yes\n" << ans.size() << '\n';
        for (const string& s : ans) {
            cout << s << '\n';
        }
    }
    
    return 0;
}