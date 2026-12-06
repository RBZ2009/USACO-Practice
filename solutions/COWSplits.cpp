/*
因为字母必须配对消除，并且可以任意临时去掉任意字符，所以N为奇数时一定不可能消除，N为偶数时一定可以在1<=M<=3步内消除（分别消除C、O、W）
所以对于这道题，可以快速验证是否支持M=1，如果不行就尝试M=2，M=2不行就直接使用通用方法构造N=3.所以关键在于怎么尝试M=2
考虑M=1：
此时字符串必须能直接从中心点分开成完全相同的两个子字符串（大字符串本身就是square string）
考虑M=2:
N=2一定是由两次消除组成的，先考虑第一次消除。
-------------以下为看题解之后的解答
注意到，因为主串是由COW的不同排列构成的，所以任意两个单元之间的最长公共子串长度至少为2
所以构造M=2的方式为：
1.从中间分开主串
2.对于分割线两边的字符串，对于每一对单元，找出最小公共子串并提取到另外一个组，剩下的刚好也匹配，所以就刚好让整体构成两个平方字符串
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    int T;
    cin >> T;
    int k;
    cin >> k;
    vector<int> ans(T,0);
    vector<vector<int>> methods(T,vector<int>{});
    for (int t = 0; t < T; t++) {
        int N;
        cin >> N;
        vector<int> round(3*N,1);//表示第i个字符在第几轮消除（1或2）
        vector<int> mystr(3*N,0);//用数字代表字符
        for (int i = 0; i < 3*N; i++) {
            char tc;
            cin >> tc;
            if (tc == 'C') {
                mystr[i] = 1;
            } else {
                if (tc == 'O') {
                    mystr[i] = 2;
                } else {
                    mystr[i] = 3;
                }
            }
        }
        //是奇数直接判定无解
        if (N % 2 != 0) {
            ans[t] = -1;
            continue;
        }
        //判断是否能直接M=1解决；
        if(equal(mystr.begin(),mystr.begin() + (3*N)/2, mystr.begin() + (3*N)/2)) {
            ans[t] = 1;
            round.assign(N*3,1);
        } else {
            ans[t] = 2;
            for (int l = 0; l < (N*3)/2; l += 3) {
                int r = l + (N*3) / 2;
                if (mystr[l] == mystr[r]) {
                    continue;
                }
                if (mystr[l] == mystr[r+1]) {
                    round[l+2] = 2;
                    round[r] = 2;
                    continue;
                }
                round[l] = 2;
                round[r+2] = 2;
            }
        }
        methods[t] = round;
    }
    for (int t = 0; t < T; t++) {
        cout << ans[t] << '\n';
        if (ans[t] != -1) {
            for (int next : methods[t]) {
                cout << next << ' ';
            }
            cout << '\n';
        }
    }
}