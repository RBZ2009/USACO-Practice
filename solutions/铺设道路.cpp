/*
由于是连续减，所以使用差分
差分完了以后可以发现每次更新就是在前面的某个地方减一，在后面的某个地方加一。因为整个数组都是正的，所以差分数组必然总正大于总负
所以每一对正负抵消需要消耗时间，所有正负消完以后会剩余一些正，此时每个正消耗一点时间。
设正总和为ps，负总和为ns，则总时间为ns+(ps - ns) = ps
*/
#include <iostream>
#include <vector>
using namespace std;
int main () {
    int n;
    cin >> n;
    vector<int> num(n+1,0);
    vector<int> d(n+1,0);
    int ans = 0;
    for (int i = 1; i <= n ;i++) {
        cin >> num[i];
        d[i] = num[i] - num[i-1];
    }
    for (int i = 1; i <= n ;i++) {
        ans += max(0,d[i]);
    }
    cout << ans << '\n';
    return 0;
}