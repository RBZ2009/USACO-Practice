//使用Floyd算法求两点间最短距离，再检测负权环,如果任意点到自己的最短小于0，则存在负权环
#include <iostream>
#include <vector>
using namespace std;
vector<vector<int>> st; //sd[i][j]代表从i点到j点的最短时间,虫洞时间为负；
// vector<vector<int>> pn; //pn[i][j]代表从i点到j点走最短距离的时候，j点的前驱
int F,N,M,W;
vector<bool> ans;
int main() {
    cin >> F;
    for (int f = 0; f < F; f++) {
        cin >> N >> M >> W;
        st.assign(N+1, vector<int> (N+1,100000));//100000及以上代表无直接联通
        //双向道路,取最短
        for (int m = 0; m < M; m++) {
            int S, E, T;
            cin >> S >> E >> T;
            st[S][E] = min(st[S][E],T);
            st[E][S] = st[S][E];
        }
        //虫洞,虫洞负距离直接覆盖道路距离
        for (int w = 0; w < W; w++) {
            int S,E,TB;
            cin >> S >> E >> TB;
            st[S][E] = -TB;
        }
        //不断尝试添加中间点来尝试缩短距离，不断更新前驱
        for (int k = 1; k <= N; k++) {
            for (int s = 1; s <= N; s++) {
                for (int e = 1; e <= N; e++)
                st[s][e] = min(st[s][e], st[s][k] + st[k][e]);
            }
        }
        bool found = false;
        //检测是否有负权环
        for (int i = 1; i <= N; i++) {
            if (st[i][i] < 0) {
                found = true;
                break;
            }
        }
        ans.push_back(found);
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
