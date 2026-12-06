/*
策梅洛定理
考虑玩家开始时的局面
如果玩家开始为0，则直接输（规则）
所以如果玩家开始为1-9，那么玩家可以直接拿走全部剩余石子并把0留给对方
如果玩家拿到10，那么不管拿什么回文数（1-9），都会把必胜策略留给对方，所以是必输局面
如果玩家拿到11-19，那么类似的，可以把10留给对方，所以11-19存在必胜策略
注意到，回文数不以0结尾。所以任意的结尾为0的数字均为必输局面（因为没有办法把必输局面留给对方）
所以，任意不以0结尾的数字都可以通过拿1-9个石子令对方拿到的石子数结尾为0，所以任意结尾不为0的数字都存在必胜策略。
*/
#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main() {
    int T;
    cin >> T;
    vector<char> ans(T+1,' ');
    for (int t = 1; t <= T; t++) {
        string num;
        cin >> num;
        if (num[num.length() - 1] == '0') {
            ans[t] = 'E';
        } else {
            ans[t] = 'B';
        }
    }
    for (int t = 1; t <= T; t++) {
        cout << ans[t] << '\n';
    }
    return 0;
}
