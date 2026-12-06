#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
struct DSU {
    vector<int> parent;
    int components;
    explicit DSU(int n) : parent(n+1,-1),components(n){}
    int find(int x) {
        if (parent[x] < 0) {return x;}
        return parent[x] = find(parent[x]);
    }
    bool same (int a, int b) {
        return find(a) == find(b);
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {return false;}
        if (a > b) swap(a,b);
        parent[a] += parent[b];
        parent[b] = a;
        components--;
        return true;
    }
};
struct Cow{
    int i,f,s;
};
int main () {
    int N,M;
    cin >> N >> M;
    DSU dsu = DSU(M);
    vector<Cow> cows(N+1);//牛列表，表示所有牛
    vector<Cow> left_cows = {};
    vector<vector<pair<int,int>>> tree(M+1,vector<pair<int,int>> {});//用树来存储麦片间关系
    for (int n = 1; n <= N; n++) {
        cows[n].i = n;
        cin >> cows[n].f >> cows[n].s;
    }
    //不断尝试把新牛(边)合并入，如果是非树边就存入列表
    for (int n = 1; n <= N; n++) {
        Cow cow = cows[n];
        if (dsu.unite(cow.f,cow.s)) {
            tree[cow.f].push_back({cow.s,cow.i});
            tree[cow.s].push_back({cow.f,cow.i});
        } else {
            left_cows.push_back(cow);
        }
    }
    //遍历非树边，试着作为BFS起点，如果失败了就说明是饥饿牛
    vector<int> cycle_cow(M+1,0);//记录每个联通块的选择起点边（牛）
    vector<int> hungry_cows = {};//记录饥饿的牛
    for (Cow cow : left_cows) {
        int root = dsu.find(cow.f);
        if (cycle_cow[root] == 0) {
            cycle_cow[root] = cow.i;
        } else {
            hungry_cows.push_back(cow.i);
        }
    }
    vector<int> order = {};
    vector<bool> visited(M+1,false);
    for (int m = 1; m <= M; m++) {
        int start;
        if (m == dsu.find(m)) {
            start = cycle_cow[m];
        } else {
            continue;
        }
        //找到一个联通块根，开始BFS
        queue<int> tasks;
        if (cycle_cow[m] == 0) {
            //没有非树边起点，直接从root开始
            tasks.push(m);
        } else {
            //有非树边起点，先把非树边的牛推入排序，然后从他的首选开始bfs
            order.push_back(cycle_cow[m]);
            tasks.push(cows[cycle_cow[m]].f);
        }
        while (! tasks.empty()) {
            int this_node = tasks.front();
            tasks.pop();
            visited[this_node] = true;
            for (auto &[next_node,cow_i] : tree[this_node] ) {
                if (visited[next_node]) {continue;}
                order.push_back(cow_i);
                tasks.push(next_node);
            }
        }
        

    }
    cout << hungry_cows.size() << '\n';
    for (int ans : order) {
        cout << ans << '\n';
    }
    for (int ans : hungry_cows) {
        cout << ans << '\n';
    }


    
}