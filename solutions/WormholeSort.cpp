//用一个并查集来表示连通关系。每次检验逐个检查每头奶牛是否和目标位置连通。通过重复构建来减少检验次数，用二分答案来缩小范围
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
vector<int> p; //表示初始奶牛位置，目标是每一个p[i]和i在同一连通块
struct DSU {
    vector<int> parent; // 记录每一个点的父节点
    int components;
    explicit DSU(int n) : parent(n+1,-1), components(n) {}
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
        if (a==b) {return false;}
        if (parent[a] > parent[b]) {swap(a,b);} //确保a的值更小（代表负的更多，size更大）
        parent[a] += parent[b]; //先合并size
        parent[b] = a;
        components--;
        return true;
    }

    int size(int x) {
        return -parent[find(x)];
    }
};

struct Edge {int u,v,w;};

int main () {
    int N,M;
    cin >> N >> M;
    p.assign(N+1,0);
    bool sorted = true;
    for (int n = 1; n <= N; n++) {
        cin >> p[n];
        if (p[n] != n) sorted = false;
    }
    vector<Edge> edges(M+1);
    int max_width = 0;
    for (int m = 1; m <= M; m++) {
        cin >> edges[m].u >> edges[m].v >> edges[m].w;
        max_width = max(max_width, edges[m].w);
    }
    if (sorted) {
        cout << -1 << '\n';
        return 0;
    }
    auto check = [&](int width) {
        DSU dsu(N);
        for (auto edge : edges) {
            if (edge.w >= width) {
                dsu.unite(edge.u,edge.v);
            }
        }
        for (int i = 1; i <= N; i++) {
            if (! dsu.same(i,p[i])) return false;
        }
        return true;
    };

    int l = 1;
    int r = max_width;
    while (l + 1 != r) {
        int mid = (l + r) / 2;
        bool result = check(mid);
        if (result) {
            l = mid;
        } else {
            r = mid;
        }
    }
    cout << l;
    return 0;
}