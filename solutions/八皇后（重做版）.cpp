/*
限制：
1.row-1不重复（范围0-n-1）
2.col-1不重复(范围0-n-1)
3.r+c-2不重复（范围0-2n-2）
4.r-c+5不重复（范围0-2n-2）
用全局状态+DFS探索，从小列号开始尝试
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
vector<bool> col;
vector<bool> rpc;
vector<bool> rmc;
vector<int> path = {};
vector<vector<int>> ans = {};
int n;
int cur_row;
void dfs(int c) {
    cur_row++;
    path.push_back(c);
    col[c-1] = true;
    rpc[cur_row+c-2] = true;
    rmc[cur_row-c+n-1] = true;
    if (cur_row == n) {
        ans.push_back(path);
        col[c-1] = false;
        rpc[cur_row+c-2] = false;
        rmc[cur_row-c+n-1] = false;
        path.pop_back();
        cur_row--;
        return;
    }
    for (int nc = 1; nc <= n; nc++) {
        if ((col[nc-1] == false) && (rpc[cur_row+1+nc-2] == false) && (rmc[cur_row+1-nc+n-1] == false)) {
            dfs(nc);
        }
    }
    col[c-1] = false;
    rpc[cur_row+c-2] = false;
    rmc[cur_row-c+n-1] = false;
    path.pop_back();
    cur_row--;
    return;
}
int main() {
    cin >> n;
    col.assign(n,false);
    rpc.assign(2*n-1,false);
    rmc.assign(2*n-1,false);
    cur_row = 0;
    for (int sc = 1; sc <= n; sc++) {
        dfs(sc);
    }
    for (int i = 0; i < 3; i++) {
        for (int c : ans[i]) {
            cout << c << ' ';
        }
        cout << '\n';
    }
    cout << ans.size() << '\n';
}