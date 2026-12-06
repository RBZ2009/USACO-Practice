#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;
int main () {
    int T;
    cin >> T;
    vector<string> x(T," ");
    for (int i = 0; i < T; i++) {
        getline(cin >> ws ,x[i]);
    }
    for (int i = 0; i < T; i++) {
        string snum = x[i];
        long long ans = 0;
        //进行一次强制转换
        for (int x = 0; x < snum.length(); x++) {
            if (snum[x] != '0' && snum[x] != '1') {
                for (int y = x; y < snum.length(); y++) {
                    snum[y] = ((snum[y] - '0') % 2) + '0';
                }
                ans++;
                break;
            }
        }
        long long pbase = 0;
        long long base = 1;
        for (int i = snum.length() - 1; i >= 0; i--) {
            if(snum[i] == '1') {
                ans += base % (1000000000LL + 7LL);
                ans += pbase % (1000000000LL + 7LL);
                ans %= (1000000000LL + 7LL);
            }
            pbase = base % (1000000000LL + 7LL);
            base = base * 2 % (1000000000LL + 7LL);
        }
        cout << ans << '\n';
    }
    return 0;
}