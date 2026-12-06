#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <functional>
#include <algorithm>
using namespace std;
int main () {
    int n;
    cin >> n;
    vector<int> a(n,0);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    sort(a.begin(),a.end());
    //给每一个实力值维护一个小根堆，新实力值创建新组
    map<int, priority_queue<int, vector<int>, greater<int>>> groups;
    for (int x : a) {
        if (! groups[x-1].empty()) {
            int min_len = groups[x-1].top();
            groups[x-1].pop();
            groups[x].push(min_len+1);
        } else {
            groups[x].push(1);
        }
    }
    //统计全局最小长度
    int f_min_len = 100000000;
    for (int i = 0; i < n; i++) {
        int x = a[i];
        if (groups[x].empty()) {
            continue;
        }
        f_min_len = min(f_min_len, groups[x].top());
    }
    cout << f_min_len << '\n';
}
