/*
把位置映射为节点，把转换映射为单向边。求的就是构建出的图有多少环上节点，可以考虑用3色法
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int N;
vector<int> to;
vector<int> label;
int ans;
void dfs(int u) {
    label[u] = 1;
    int v = to[u];
    if (label[v] == 0) {
        dfs(v);
    } else {
        if (label[v] == 1) {
            int x = v;
            do {
                ans++;
                x = to[x];
            } while (x != v);
        }
    }
    label[u] = 2;
}
int main () {
    cin >> N;
    to.assign(N+1,0);
    label.assign(N+1,0);
    for (int n = 1; n <= N; n++) {
        cin >> to[n];
    }
    for (int n = 1; n <= N; n++) {
        if (label[n] == 0) {
            dfs(n);
        }
    }
    cout << ans << '\n';
    return 0;
}