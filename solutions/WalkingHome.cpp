//总共向下走N-1步，向右走N-1步，DFS寻找路线，每一步两种选择，继续走或者转向并走一步
//不允许一开始就转向，因为一开始转向会导致部分重复
#include <iostream>
#include <vector>
using namespace std;
vector<vector<bool>> grid;
int dir = 0; //0达标向下走，1代表向右走
vector<int> dx = {1,0};
vector<int> dy = {0,1};
int T;
int K;
int N;
int r_step;
int d_step;
int turn_count;
int my_count;
//递归dfs
void dfs(bool turn) {
    //对于转向已经不符合进行剪枝
    if (turn_count > K || (turn && turn_count >= K)) {
        return;
    }
    //对于用完转完次数但是还没有到达一个边界的情况进行剪枝
    if (turn_count == K) {
        if (dir == 0 && r_step != N - 1) {
            return;
        }
        if (dir == 1 && d_step != N - 1) {
            return;
        }
    }
    //处理转向
    if (turn) {
        turn_count += 1;
        dir = (dir + 1) % 2;
    }
    //处理这一步,先判断是否遇到障碍
    //越界情况
    if (d_step + dx[dir] >= N || r_step + dy[dir] >= N) {
        if (turn) {
            turn_count -= 1;
            dir = (dir + 1) % 2;
        }
        return;
    }
    //遇到障碍直接返回，还原方向
    if (grid[d_step + dx[dir]][r_step + dy[dir]]) {
        if (turn) {
            turn_count -= 1;
            dir = (dir + 1) % 2;
        }
        return;
    }
    d_step += dx[dir];
    r_step += dy[dir];

    //处理终点
    if (r_step == N-1 && d_step == N-1) {
        //判断是否符合要求
        if (turn_count <= K) {
            my_count += 1;
        }
        //撤销
        d_step -= dx[dir];
        r_step -= dy[dir];
        if (turn) {
            turn_count -= 1;
            dir = (dir + 1) % 2;
        }
        return;
    }

    //对于下一步尝试转向和前进
    dfs(true);
    dfs(false);

    //撤销
    d_step -= dx[dir];
    r_step -= dy[dir];
    if (turn) {
        turn_count -= 1;
        dir = (dir + 1) % 2;
    }
}
int main () {
    cin >> T;
    vector<int> ans = {};
    for (int t = 0; t < T; t++) {
        my_count = 0;
        turn_count = 0;
        d_step = 0;
        r_step = 0;
        cin >> N >> K;
        grid.assign(N,vector<bool> (N,false));
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                char this_p;
                cin >> this_p;
                grid[i][j] = this_p == 'H' ? true : false;
            }
        }
        //尝试两种初始方向，第一步不转向
        dir = 0;
        dfs(false);
        dir = 1;
        dfs(false);
        ans.push_back(my_count);
    }
    for (int t = 0; t < T; t++) {
        cout << ans[t] << '\n';
    }
    return 0;
}