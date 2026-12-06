//算出差多少chip，然后以最低性价比的方式获得其余chips算添加的chip数量
/*
实际上算的是最坏情况
对于Cb > Ca (多b换少a)：
这种情况下最坏的情况是收到的chip大部分为b，直到最后一组b差一个的时候开始全部收到a（这样最后一组凑不齐）
对于Ca > Cb:
这样的话最坏的情况是收到大部分为a，在最后差一个的时候收到的全部为b
*/
#include <iostream>
#include <vector>
using namespace std;
int main() {
    int T;
    cin >> T;
    vector<long long> ans(T,0);
    for (int t = 0; t < T; t++) {
        long long A, B, Ca, Cb, fa, rq;
        cin >> A >> B >> Ca >> Cb >> fa;
        rq = max(fa - A - (B / Cb) * Ca, 0LL);
        A = 0;
        B = B % Cb;
        if (rq == 0) {
            ans[t] = 0;
            continue;
        }
        if (Ca < Cb) {
            if (rq % Ca == 0) {
                //特判刚好够分
                ans[t] += (rq / Ca - 1) * Cb - B + Cb - 1;
                rq = Ca;
            } else {
                ans[t] += (rq / Ca) * Cb - B + Cb - 1;
                rq = rq % Ca;
            }
            ans[t] += rq;
        } else {
            ans[t] += rq - 1; // 大部分为A
            ans[t] += Cb - B - 1; //欠一个b
            ans[t] += 1; //不管得到a还是b均会超过
        }
    }
    for (int t = 0; t < T; t++){
        cout << ans[t] << '\n';
    }

    return 0;
}