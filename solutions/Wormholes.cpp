// 如果回到起点还没有达到时间回溯就剪枝（因为一定没有直接出发耗时短）
// 累计时间到达10000秒剪枝
// 用双向道路构建邻接表
// 用虫洞构建单向路并记录时间
// dfs搜索每一步选择走向哪一个点
// 不允许回到上一步的点
// 因为两个田地直接可能存在多个路径,只记录最短时间的路径作为时间
#include <iostream>
#include <vector>
using namespace std;
long long time_used; //从终点出发的绝对时间
long long time_back; //积累的回溯时间
int F,N,M,W;
int start;
bool possible;
vector<bool> ans;
vector<vector<int>> adj; // 记录一个点周围的所有可达点,adj[i]表示i点的所有临接点的列表
vector<vector<int>> rdt; // 记录从i点到j点的最短用时（仅一步可达）
vector<vector<int>> whd; // whd[i]为i点起点通过虫洞抵达所有目的地点的编号
vector<vector<int>> wht; // wht[i]为i点起点通过虫洞到达j点以后回溯的时间,没有虫洞时为-1
void dfs(int choice, int previous, bool is_wh) {
    //超时剪枝
    if (time_used > 10000) {
        return;
    }
    //处理是虫洞的情况
    if (is_wh) {
        //更新时间,起点是原位置,所以用原位置来获取回溯时间
        time_back += wht[previous][choice];
    } else {
        // 处理不是虫洞的情况
        // 更新时间
        time_used += rdt[previous][choice];
    }
    // 处理回到起点的情况
    if (choice == start) {
        //如果达到目标就改全局变量，然后回溯并返回，跳出所有搜索
        if (time_used < time_back) {
            possible = true;
        }
        //回溯并跳出
        if (is_wh) {
            time_back -= wht[previous][choice];
        } else {
            // 处理不是虫洞的情况
            // 更新时间
            time_used -= rdt[previous][choice];
        }
        return;
    }


    // 探索下一个点
    //探索所有道路连接点
    for (int next : adj[choice]) {
        //不允许回到上一步的点
        if (next == previous) {
            continue;
        }
        //递归探索
        dfs(next, choice, false);
        // 发现可能解直接跳出
        if (possible) {
            break;
        }
    }
    // 探索所有虫洞连接的点
    for (int next : whd[choice]) {
        dfs(next, choice, true);
        if (possible) {
            break;
        }
    }
    //回溯
    if (is_wh) {
        time_back -= wht[previous][choice];
    } else {
        // 处理不是虫洞的情况
        // 更新时间
        time_used -= rdt[previous][choice];
    }
    return;
}

int main () {
    cin >> F;
    ans = {};
    for (int f = 0; f < F; f++) {
        cin >> N >> M >> W;
        possible = false;
        adj.assign(N+1,{});
        rdt.assign(N+1, vector<int> (N+1, 100000000));
        whd.assign(N+1, {});
        wht.assign(N+1, vector<int> (N+1, 0));
        // 输入道路数据
        for (int m = 0; m < M; m++) {
            int S;
            int E;
            int T;
            cin >> S >> E >> T;
            adj[S].push_back(E);
            adj[E].push_back(S);
            rdt[S][E] =  min(rdt[S][E],T);
            rdt[E][S] = rdt[S][E];
        }
        // 输入虫洞数据
        for (int w = 0; w < W; w++) {
            int S;
            int E;
            int T;
            cin >> S >> E >> T;
            whd[S].push_back(E);
            wht[S][E] = max(wht[S][E], T);
        }
        // 给虚拟起点添加通往所有节点的单向道路
        for (int a = 1; a <= N; a++) {
            adj[0].push_back(a);
            rdt[0][a] = 0;
        }
        //尝试每一个起点
        for (start = 1; start <= N; start++) {
            dfs(start, 0, false);
            if (possible) {break;}
        }
        if (possible) {
            ans.push_back(true);
        } else {
            ans.push_back(false);
        }
    }
    for (int f = 0; f < F; f++) {
        if (ans[f]) {
            cout << "YES";
        } else {
            cout << "NO";
        }
        cout << '\n';
    }
}