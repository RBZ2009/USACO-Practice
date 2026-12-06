/*
策略：
因为只需要构造出任意一种可以再2M步内完成的方案，所以平均每个字符可以获得两次调换机会
用一个数组存储每一个字符的所有出现位置
对于每一个位置：
第一步判断是否需要调配
如果需要调配：
从目标字符里面找到一个位置，然后判断是否需要组内调换，如果需要，就调换再加入
组内调换注意维护

*/
#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
struct position {
    int x, u;
};
int main () {
    int T;
    cin >> T;
    vector<int> steps(T,0);
    vector<vector<vector<int>>> methods(T);
    for (int c = 0; c < T; c++) {
        int N,M;
        cin >> N >> M;
        vector<int> t(M,0);
        for (int i = 0; i <  M; i++) {
            char letter;
            cin >> letter;
            t[i] = letter - 'a';
        }
        //用一个数组来存储每一个字符串里面包含的每个字母的数量,quantity[x][i]表示sx字符串里面i号字母的数量
        //注意，quantity表示可用的数量，所以随着i推进，需要把s[1]里面已经固定的进行数量移除
        vector<vector<int>> quantity(N+1, vector<int> (26, 0));
        //用一个数组来记录字符串，字符直接用整数表示
        vector<vector<int>> s(N+1, vector<int> (M,0));
        for (int x = 1; x <= N; x++) {
            for (int i = 0; i < M; i++) {
                char letter;
                cin >> letter;
                quantity[x][letter - 'a']++;
                s[x][i] = letter - 'a';
            }
        }
        //开始逐个处理每个字符
        int count = 0;
        for (int i = 0; i < M; i++) {
            //先判断是否直接匹配
            int target = t[i];
            if (s[1][i] == target) {quantity[1][target]--;continue;}
            //寻找
            //先从s[1]里面寻找
            if (quantity[1][target] > 0) {
                //可以进行一步调换
                for (int j = i + 1; j < M; j++) {
                    if (s[1][j] == target) {
                        //找到了，可以进行调换
                        steps[c]++;
                        methods[c].push_back({1, 1, i+1, j+1});
                        swap(s[1][i], s[1][j]);
                        quantity[1][target]--;
                        break;
                    }
                }
                continue;
            }
            //从其余组里寻找
            for (int x = 2; x <= N; x++) {
                if (quantity[x][target] == 0) {continue;}
                //找到了目标组，开始寻找目标位置
                for (int j = 0; j < M; j++) {
                    if (s[x][j] == target) {
                        //找到了目标位置
                        //判断是否需要组内换位
                        if (i != j) {
                            //需要换位置
                            steps[c]++;
                            methods[c].push_back({1, x, i+1, j+1});
                            swap(s[x][i],s[x][j]);
                        }
                        //进行垂直调换
                        steps[c]++;
                        methods[c].push_back({2, 1, x, i+1});
                        quantity[1][s[1][i]]--;
                        quantity[x][s[x][i]]--;
                        quantity[x][s[1][i]]++;
                        swap(s[1][i], s[x][i]);
                        break;
                    }
                }
                break;
            }
        }
    }
    for (int c = 0; c < T; c++) {
        cout << steps[c] << '\n';
        for (int m = 0; m < steps[c]; m++) {
            for (int a : methods[c][m]) {
                cout << a << ' ';
            }
            cout << '\n';
        }
    }
    return 0;
}