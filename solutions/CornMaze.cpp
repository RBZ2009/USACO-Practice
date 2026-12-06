#include <iostream>
#include <vector>
#include <utility>
#include <queue>
using namespace std;
vector<vector<int>> times;//表示从起点到[i][j]点的最短时间
vector<vector<pair<int,int>>> portal(27,vector<pair<int,int>> {});//portal i 表示字典序i的字母的传送门的两个点的坐标
pair<int,int> the_end;
pair<int,int> start;
vector<vector<int>> grid;//代表迷宫，-1为障碍，0为通道，1-100为传送门，-2是start，-3是终点
int N,M;
int main() {
    cin >> N >> M;
    bool found = false;
    times.assign(N,vector<int> (M,-1));//初始化为-1，表示还未探索
    grid.assign(N, vector<int> (M,0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            char this_char;
            cin >> this_char;
            switch (this_char) {
                case '#' : grid[i][j] = -1; break;
                case '.' : grid[i][j] = 0; break;
                case '@' : grid[i][j] = -2; start = pair<int,int> {i, j}; break;
                case '=' : grid[i][j] = -3; the_end = pair<int,int> {i, j}; break;
                default :
                    int my_index = this_char - 'A' + 1;
                    grid[i][j] = my_index;
                    portal[my_index].push_back(pair<int,int>{i,j});
            }
        }
    }
    times[start.first][start.second] = 0;
    queue<pair<int,int>> tasks;
    tasks.push(start);
    vector<int> dxs = {0,-1,0,1};
    vector<int> dys = {1,0,-1,0};
    while (! tasks.empty()) {
        auto this_point = tasks.front();
        tasks.pop();
        int x = this_point.first;
        int y = this_point.second;
        int this_time = times[x][y];
        for (int i = 0; i < 4; i++) {
            int nx = x + dxs[i];
            int ny = y + dys[i];
            //越界
            if (nx < 0 || nx >= N || ny < 0 || ny >= M) {
                continue;
            }
            //墙壁
            if (grid[nx][ny] == -1) {
                continue;
            }
            //遇到传送门直接传送，改坐标
            if (grid[nx][ny] >= 1) {
                int my_index = grid[nx][ny];
                pair<int,int> dest = portal[my_index][0] == pair<int,int> {nx, ny} ? portal[my_index][1] : portal[my_index][0];
                nx = dest.first;
                ny = dest.second; 
            }
            //检查是否已经探索过
            if (times[nx][ny] != -1) {
                continue;
            }
            //标记
            times[nx][ny] = this_time + 1;
            //检查是否为终点
            if (grid[nx][ny] == -3) {
                found = true;
                break;
            }
            //加入队列
            tasks.push(pair<int,int> {nx,ny});
        }
        if (found) {
            break;
        }
    }
    cout << times[the_end.first][the_end.second];
    return 0;
}