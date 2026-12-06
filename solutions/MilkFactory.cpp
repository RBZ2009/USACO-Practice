#include <iostream>
#include <fstream>
#include <vector>
#include <set>
using namespace std;
vector<vector<int>> nextnodes;
vector<int> path;//存储已经搜索的路径
vector<set<int>> reach;//reach[i]表示能到达编号为i的站点的其他站点
int N, start, dest;
void dfs(int node) {
    //保存路径记录
    for (int i = 0; i < path.size(); i++) {
        reach[node].insert(path[i]);
    };
    path.push_back(node);
    //搜索到末尾节点时停止
    if (nextnodes[node].size() == 0) {
        return;
    };
    //对于每一个下端节点进行搜索
    for (int i = 0; i < nextnodes[node].size(); i++) {
        dfs(nextnodes[node][i]);
        //恢复状态
        path.pop_back();
    };
};
int main() {
    ifstream fin("factory.in",ios::in);
    ofstream fout("factory.out",ios::out);
    fin >> N;
    vector<set<int>> temp1(N + 1,set<int>());
    reach = temp1;
    vector<vector<int>> temp(N + 1, vector<int>(0)) ;
    nextnodes = temp; //nextnode[i]表示在编号为i的站点，能一步到达的所有其他站点
    path = {};
    for (int i = 0; i < N - 1; i++) {
        fin >> start;
        fin >> dest;
        nextnodes[start].push_back(dest);
    };
    for (int i = 1; i <= N; i++) {
        dfs(i);
        path.pop_back();
    };
    for (int i = 1; i <= N; i++) {
        if (reach[i].size() == N - 1) {
            fout << i;
            return 0;
        };
    };
    fout << -1;
	return 0;
}