//枚举奶牛，对于每一个奶牛查询其邻接点（直接连接的点），dfs递归查找这个网里面的所有节点，全部标记为已查询，并记录这个新发现的网的最max_x,max_y,min_x,min_y。
//跳过已被标记过的节点，类似于泛洪算法
#include <iostream>
#include <vector>
using namespace std;
struct Point {
    long long x;
    long long y;
};
struct Net {
    long long max_x;
    long long max_y;
    long long min_x;
    long long min_y;
};
vector<Point> cows; //奶牛的数组
vector<vector<int>> adj; //adj[i]表示i号奶牛的所有邻接点的数组
vector<bool> label; //label[i]表示奶牛i是否被标记过，默认为false
vector<Net> nets; //所有哞网
//dfs查找
void dfs(int my_index) {
    //标记
    label[my_index] = true;
    //入网
    nets.back().max_x = max(nets.back().max_x, cows[my_index].x);
    nets.back().max_y = max(nets.back().max_y, cows[my_index].y);
    nets.back().min_x = min(nets.back().min_x, cows[my_index].x);
    nets.back().min_y = min(nets.back().min_y, cows[my_index].y);
    //探索
    for (int next_index : adj[my_index]) {
        //如果已经标记过就跳过
        if (label[next_index]) {
            continue;
        }
        dfs(next_index);
    }
}

int main () {
    long long N,M;
    cin >> N >> M;
    cows.assign(N+1,Point {-1,-1});
    adj.assign(N+1,{});
    label.assign(N+1, false);
    nets = {};
    for (int n = 1; n <= N; n++) {
        long long x,y;
        cin >> x >> y;
        cows[n].x = x;
        cows[n].y = y;
    }
    for (int m = 0; m < M; m++) {
        long long s,e;
        cin >> s >> e;
        adj[s].push_back(e);
        adj[e].push_back(s);
    }
    for (int n = 1; n <= N; n++) {
        //标记过就跳过
        if (label[n]) {
            continue;
        }
        //没被标记过说明是新的网
        nets.push_back({-1,-1,1000000000,1000000000});
        dfs(n);
    }
    //找周长最小的网
    long long min_perimeter = 9000000000000;
    for (Net net : nets) {
        min_perimeter = min(min_perimeter,(net.max_x - net.min_x + net.max_y - net.min_y)*2);
    }
    cout << min_perimeter;
    return 0;
}