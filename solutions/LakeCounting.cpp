#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;
int main() {
    int N, M;
    cin >> N >> M;
    int counted = 0;
    vector<vector<bool>> grid(N+1, vector<bool> (M+1,false));
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j<= M; j++) {
            char in;
            cin >> in;
            if (in == 'W') {
                grid[i][j] = true;
            }
        }
    }
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            if (! grid[i][j]) {
                continue;
            }
            counted++;
            stack<vector<int>> discovered;
            discovered.push(vector<int> {i,j});
            grid[i][j] = false;
            while (! discovered.empty()) {
                int x = discovered.top()[0];
                int y = discovered.top()[1];
                discovered.pop();
                for(int t1 = -1; t1 <= 1; t1++) {
                    for (int t2 = -1; t2 <= 1; t2++) {
                        if(t1 == 0 && t2 == 0) {continue;}
                        int newx,newy;
                        newx = x + t1;
                        newy = y + t2;
                        if (newx >= 1 && newx <= N && newy >= 1 && newy <= M) {
                            if (grid[newx][newy]) {
                                grid[newx][newy] = false;
                                discovered.push(vector<int> {newx,newy});
                            }
                        } 
                    }
                }
            }
        }
    }
    cout << counted;
    return 0;
}