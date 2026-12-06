/*
可以先计数，统计每一个整数的数量
要让mex等于i，必须满足：
i之前的每一个位都有数字
i的位置没有数字
可以建两个数组
1.q[i]表示每个整数的数量
2.x[i]表示需要把0-i填满需要的移动次数
每一个数所需的移动次数就是移除成本q[i]+把前面数填上的成本，但是要考虑把两者同时变动
所以对于每一个i，填数的成本实际上是q[i] + max(x[i-1]-q[i],0)
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main () {
    int N;
    cin >> N;
    vector<int> q(N+1,0);
    vector<int> x(N+1,0);
    for (int n = 0; n < N; n++) {
        int a;
        cin >> a;
        q[a]++;
    }
    //对于0进行特殊处理
    x[0] = q[0] > 0 ? 0 : 1;
    cout << q[0] << '\n';
    for (int i = 1; i <= N; i++) {
        x[i] = x[i-1] + (q[i] == 0 ? 1 : 0);
        cout << q[i] + max (x[i-1] - q[i],0) << '\n';
    }
    return 0;
}