/*
木板的总长度必然大于或等于牛总数（假设每一个牛棚单独放木板）。
可以给相邻牛棚一整块木板（这样可以在不增加总长度的情况下减少木板数量）
此时判断木板数量是否符合要求，如果不符合要求，那么就必须把现有的木板进行连通，每次连通可以减少木板数量，但是会增加总长度，总长度会增加原本两块木板之间的距离
所以可以尽量选择距离短的木板进行连通，直到木板数量符合要求
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main () {
    int m,s,c;
    cin >> m >> s >> c;
    vector<int> gap = {};
    vector<int> p(c+1,0);
    int total_length = c;
    int quantity = c;
    for (int i = 1; i <= c; i++) {
        cin >> p[i];
    }
    sort(p.begin(),p.end());
    //进行无损连通，并统计间隔
    for (int i = 2; i <= c; i++) {
        if (p[i] == p[i-1] + 1) {
            quantity--;
        } else {
            gap.push_back(p[i] - p[i-1] - 1);
        }
    }
    //检查是否已经符合要求
    if (quantity <= m) {
        cout << total_length << '\n';
        return 0;
    }
    //进行有损失的合并，优先填充小空隙
    sort(gap.begin(),gap.end());
    for (int i = 0; i < quantity - m; i++) {
        total_length += gap[i];
    }
    cout << total_length << '\n';
    return 0;
}