#include <iostream>
#include <vector>
#include <set>
#include <queue>
#include <algorithm>
#include <stack>
#include <cmath>
using namespace std;
int main() {
    long long t,n,q;
    cin >> n >> q;
    vector<long long> answers;
    vector<long long> a(n+1,0);
    vector<vector<long long>> adj(n+1,vector<long long> {});
    vector<long long> parent(n+1,-1);
    vector<long long> depth(n+1,-1);
    vector<long long> b(n+1,0);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n-1; i++) {
        long long x,y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    depth[1] = 0;
    parent[1] = 1;
    stack<long long> discovered;
    discovered.push(1);
    while(discovered.size() != 0) {
        long long x = discovered.top();
        discovered.pop();
        for (long long y : adj[x]) {
            if (x != y && parent[x] != y) {
                parent[y] = x;
                depth[y] = depth[x] + 1;
                discovered.push(y);
            }
        }
    }
    set<long long> missing;
    for (int i = 0; i <= n; i++) {
        missing.insert(i);
    }
    stack<vector<long long>> operations;
    operations.push({1,1});
    while(operations.size() > 0) {
        long long x, op;
        x = operations.top()[0];
        op = operations.top()[1];
        operations.pop();
        if (op == 1) {
            missing.erase(a[x]);
            b[x] = *missing.begin();
            operations.push({x,2});
            for (long long y : adj[x]) {
                if (y != parent[x] ) {
                    operations.push({y,1});
                }
            }
        } else {
            missing.insert(a[x]);
        }
        
    } 
    long long log = 1;
    while ((1LL << log) <= n) {
        log += 1;
    }
    vector<vector<long long>> up(log,vector<long long>(n+1,0));
    vector<vector<long long>> mn(log,vector<long long>(n+1,0));
    for (long long x = 1; x <= n; x++) {
        up[0][x] = parent[x];
        if (a[x] > 0) {
            mn[0][x] = a[x];
        } else {
            if (a[x] == 0) {
                mn[0][x] = n;
            }
        }
    }
    for (long long j = 1; j <= log - 1; j++) {
        for (long long x = 1; x <= n; x++) {
            long long p = up[j - 1][x];
            up[j][x] = up[j - 1][p];
            mn[j][x] = min(mn[j-1][x],mn[j-1][p]);
        }
    }
    t = n;
    for (long long i = 0; i < q; i++) {
        int op;
        long long x,y,k;
        long long miv = n;
        cin >> op;
        if (op == 1) {
            cin >> x >> y >> k;
            if (k == 1) {
                continue;
            }
            if (depth[x] < depth[y]) {
                swap(x,y);
            }
            long long d = depth[x] - depth[y];
            for (long long j = log - 1; j >= 0; j--) {
                if ((1LL << j) <= d) {
                    miv = min(miv,mn[j][x]);
                    x = up[j][x];
                    d -= (1 << j);
                }
            }
            if (x==y) {
                miv = min(miv,mn[0][x]);
            } else {
                for (long long j = log - 1; j >= 0; j--) {
                    if (up[j][x] != up[j][y]) {
                        miv = min(miv,mn[j][x]);
                        miv = min(miv,mn[j][y]);
                        x = up[j][x];
                        y = up[j][y];
                    }
                }
                miv = min(miv,mn[0][x]);
                miv = min(miv,mn[0][y]);
                miv = min(miv,mn[0][parent[x]]);
            }
            t = min(t,miv);
            
        } else {
            cin >> x;
            answers.push_back(min(b[x],t));
        }
    }
    for (int i = 0; i < answers.size(); i++) {
        cout << answers[i] << '\n';
    }
    return 0;
}