#include <iostream>
#include <vector>
#include <stack>
using namespace std;
int n;
int counted;
stack<int> tasks;
vector<vector<bool>> visited;
vector<bool> col;
vector<bool> xpy;//x+y-2
vector<bool> xmy;//x-y+n-1
vector<int> ans(n+1,0);
int row;
void dfs(int c) {
    if(row > n || col[c] || xpy[row+c-2] || xmy[row-c+n-1]) {
        return;
    }
    
    col[c] = true;
    xpy[row+c-2] = true;
    xmy[row-c+n-1] = true;
    ans.push_back(c);
    if (row == n) {
        if (counted < 3) {
            for (int t = 0; t < n; t++) {
                cout << ans[t] << ' ';
            }
            cout << '\n';
        }
        counted += 1;
    }
    
    row += 1;
    for (int j = 1; j <= n; j++) {
        dfs(j);
    }
    row -= 1;

    col[c] = false;
    xpy[row+c-2] = false;
    xmy[row-c+n-1] = false;
    ans.pop_back();
}
int main() {
    cin >> n;
    ans = {};
    counted = 0;
    col.assign(n+1,false);
    xpy.assign(2*n-1,false);
    xmy.assign(2*n-1,false);
    for (int a = 1; a <= n; a++) {
        row = 1;
        dfs(a);
    }
    cout << counted;
}