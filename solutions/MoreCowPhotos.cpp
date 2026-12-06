/*
因为对称性，所以除了中间的元素以外，其他的元素必须的两两配对
统计每个身高奶牛的数量
从小到大遍历身高，数量必须大于等于2才加入统计
维护最大有效身高
统计完以后判断最大有效身高的数量是否大于等于2，如果是的话，说明中间站了连续的两个，需要-1，如果不是，说明中间还可以插入一个，需要+1
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main () {
    int T;
    cin >> T;
    vector<int> ans(T,0);
    for (int t = 0; t < T; t++) {
        int N;
        cin >> N;
        vector<int> q(N+1,0);
        for (int x = 1; x <= N; x++) {
            int h;
            cin >> h;
            q[h]++; 
        }
        int max_h = 0;
        for (int h = 1; h <= N; h++) {
            if (q[h] >= 1) {
                max_h = h;
                if (q[h] >= 2) {
                    ans[t] +=  2;
                }
            }
        }
        if (q[max_h] == 1) {
            ans[t] ++;
        } else {
            ans[t] --;
        }
    }
    for (int a : ans) {
        cout << a << '\n';
    }
    return 0;
}