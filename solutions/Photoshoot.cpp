/*
每一刻最美丽照片的尺寸都是K*K
初始化一个二维数组，表示这个格作为左下顶点的K*K正方形区域内的总和。初始都为0
每一次更新，r,c,v，在r - K + 1 <= i <= r 和c - K + 1 <= j <= c的正方形区域内的值均+v，在加和过程中更新全局最大值，每一轮结束后输出全局最大值
*/
#include <iostream>
#include <vector>
#include<algorithm>
using namespace std;
int main() {
    int N, K, Q, MB;
    cin >> N >> K >> Q;
    vector<vector<int>> beauty_sum(N+1,vector<int> (N+1, 0));
    vector<vector<int>> beauty(N+1, vector<int> (N+1,0));//表示从i,j点本身的美丽值
    vector<int> ans = {};
    MB = 0;
    for (int q = 0; q < Q; q++) {
        int r,c,v;
        cin >> r >> c >> v;
        int d = v - beauty[r][c];
        beauty[r][c] = v;
        for (int i = r; i >= r - K + 1; i--) {
            if (i <= 0) {break;}
            for (int j = c; j >= c - K + 1; j--) {
                if (j <= 0) {break;}
                beauty_sum[i][j] += d;
                MB = max(MB, beauty_sum[i][j]);
            }
        }
        ans.push_back(MB);
    }
    for (int q = 0; q < Q; q++) {
        cout << ans[q] << '\n';
    }
    return 0;
}