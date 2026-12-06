/*
c[i][j] == 0 : a[i][j] == 0
c[i][j] == 1 :
    a[i][j] == 1
    or
    a[i][j] == 0 and a[i-B][j-A] == 1
c[i][j] == 2 :
    a[i][j] == 1 and a[i-B][j-A] == 1
先把c[i][j]为0和2的处理，得到必为0和必为1的a[i][j]，然后再处理灰色
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    int T;
    cin >> T;
    vector<int> ans = {};
    for (int t = 1; t <= T; t++) {
        int N,A,B;
        cin >> N >> A >> B;
        vector<vector<int>> a(N+1,vector<int> (N+1,-1));
        vector<vector<int>> c(N+1,vector<int> (N+1,0));
        bool skip = false;
        if (A == 0 && B == 0) {
            int count = 0;
            for (int i = 1; i <= N; i++) {
                for (int j = 1; j <= N; j++) {
                    char p;
                    cin >> p;
                    if (p != 'W') {
                        count++;
                    }
                }
            }
            ans.push_back(count);
            continue;
        }
        for (int row = 1; row <= N; row++) {
            for (int col = 1; col <= N; col++) {
                char p;
                cin >> p;
                if (p == 'B') {
                    c[row][col] = 2;
                } else {
                    if (p == 'G') {
                        c[row][col] = 1;
                    }
                }
            }
        }
        //处理白色块
        for (int i = 1; i <= N; i++) {
            for (int j = 1; j <= N; j++) {
                if (c[i][j] == 0) {
                    a[i][j] = 0;
                }
            }
        }
        //处理黑色块
        for (int i = 1; i <= N; i++) {
            for (int j = 1; j <= N; j++) {
                if (c[i][j] == 2) {
                    a[i][j] = 1;
                    if (i - B >= 1 && j - A >= 1 && (a[i-B][j-A] == 1 || a[i-B][j-A] == -1)) {
                        a[i-B][j-A] = 1;
                    } else {
                        skip = true;
                        break;
                    }
                }
            }
        }
        if (skip) {ans.push_back(-1);continue;}
        //处理灰色快
        for (int i = 1; i <= N; i++) {
            for (int j = 1; j <= N; j++) {
                if (c[i][j] == 1) {
                    if (i-B >= 1 && j-A >= 1) {
                        if (a[i-B][j-A] == 0) {
                            a[i][j] = 1;
                        } else {
                            if (a[i][j] == -1) {
                                a[i][j] = 0;
                            }
                        }
                    } else {
                        a[i][j] = 1;
                    }
                }
            }
        }
        int count = 0;
        for (int i = 1; i <= N; i++) {
            for (int j = 1; j <= N; j++) {
                count += a[i][j];
            }
        }
        ans.push_back(count);
    }
    for (int t = 0; t < T; t++) {
        cout << ans[t] << '\n';
    }
    return 0;
}