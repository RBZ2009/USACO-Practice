#include <iostream>
#include <vector>
using namespace std;
long long N,M;
vector<long long> required(101,0);//i号牛栏所需的降温数
vector<long long> provide(101,0);//i号牛栏当前的冷气供应
vector<long long> a;//第i个空调的左边界
vector<long long> b;//第i个空调的右边界
vector<long long> p;//第i个空调的降低温度量
vector<long long> m;//第i个空调的价格
long long cost;
long long min_cost;
int myindex;
bool check() {
    for (int i = 1; i <= 100; i++) {
        if (provide[i] < required[i]) {
            return false;
        }
    }
    return true;
}
void dfs(bool turn_on) {
    if (check()) {
        min_cost = min(min_cost,cost);
        return;
    }
    if (myindex > M) {
        return;
    }
    if (cost > min_cost) {
        return;
    }
    if (turn_on) {
        cost += m[myindex];
        for (int x = a[myindex]; x <= b[myindex]; x++) {
            provide[x] += p[myindex];
        }
    }
    myindex += 1;
    dfs(true);
    dfs(false);
    myindex -= 1;
    if (turn_on) {
        cost -= m[myindex];
        for (int x = a[myindex]; x <= b[myindex]; x++) {
            provide[x] -= p[myindex];
        }
    }
}
int main() {
    cin >> N >> M;
    a.assign(M+1,0);
    b.assign(M+1,0);
    p.assign(M+1,0);
    m.assign(M+1,0);
    cost = 0;
    myindex = 1;
    min_cost = 1000000000LL;
    //接收牛的数据并填写降温需求数组
    for (int i = 1; i <= N; i++) {
        long long s,t,c;
        cin >> s >> t >> c;
        for (int x = s; x <= t; x++) {
            required[x] += c;
        }
    }
    //接收空调数据并填写相关数组
    for (int i = 1; i <= M; i++) {
        cin >> a[i] >> b[i] >> p[i] >> m[i];
    }
    dfs(true);
    dfs(false);

    cout << min_cost;
    return 0;
}