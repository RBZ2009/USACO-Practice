/*
麦片为节点，牛为边，所有树边的牛都可以吃到。
每一个树可以额外容纳一个连接的非树边的牛，重非树边开始BFS即可
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
struct DSU {
    vector<int> parent;
    int components;
    DSU (int n) : parent(n,-1), components(n){ }
    int find (int x) {
        if (parent[x] < 0) {return x;}
        return parent[x] = find(parent[x]);
    }
    bool same (int a, int b) {
        return find(a) == find(b);
    }
    bool unite (int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {return false;}
        if (a > b) {swap(a,b);}
        parent[a] += parent[b];
        parent[b] = a;
        components--;
        return true;
    }
};
struct cow {
    int ci;
    int f;
    int s;
};
int main () {
    int N,M;
    cin >> N >> M;
    vector<vector<pair<int,int>>> tree(M);
    vector<cow> cows (N);
    for (int i = 0 ; i < N; i++) {
        cin >> cows[i].f >> cows[i].s;
        cows[i].f--;
        cows[i].s--;
        cows[i].ci = i;
    }
    vector<cow> extra_cows = {};
    DSU dsu = DSU(M);
    for (cow this_cow : cows) {
        if (dsu.unite(this_cow.f,this_cow.s)) {
            tree[this_cow.f].push_back({this_cow.s,this_cow.ci});
            tree[this_cow.s].push_back({this_cow.f,this_cow.ci});
        } else {
            extra_cows.push_back(this_cow);
        }
    }
    vector<int> hungry = {};
    vector <bool> visited(M,false);
    vector<int> order;
    for (cow this_cow : extra_cows) {
        if (visited[this_cow.f]) {hungry.push_back(this_cow.ci); continue;}
        queue<int> tasks;
        int u = this_cow.f;
        order.push_back(this_cow.ci);
        tasks.push(u);
        while (! tasks.empty()) {
            u = tasks.front();
            tasks.pop();
            visited[u] = true;
            for (pair<int,int> next_n : tree[u]) {
                if (visited[next_n.first]) {continue;}
                order.push_back(next_n.second);
                tasks.push(next_n.first);
            }
        }
    }
    for (int i = 0; i < N; i++) {
        cow this_cow = cows[i];
        if (visited[this_cow.f]) {continue;}
        if (visited[this_cow.f]) {hungry.push_back(this_cow.ci); continue;}
        queue<int> tasks;
        int u = this_cow.f;
        order.push_back(this_cow.ci);
        tasks.push(u);
        while (! tasks.empty()) {
            u = tasks.front();
            tasks.pop();
            visited[u] = true;
            for (pair<int,int> next_n : tree[u]) {
                if (visited[next_n.first]) {continue;}
                order.push_back(next_n.second);
                tasks.push(next_n.first);
            }
        }
    }
    order.insert(order.end(),hungry.begin(),hungry.end());
    cout << hungry.size() << '\n';
    for (int x : order) {
        cout << x+1 << '\n';
    }
    return 0;
}