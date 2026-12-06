/*
对于i,j,k
设si = sj = c
如果确定了c，那么i就是从l往右第一个满足si != c的字符，所以直接确定了i和k，此时j的最理想位置是正中间，从中间分别向左右寻找即可
可以通过前缀和预处理数组来得到区间内的26字母分别数量
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main () {
    int N,Q;
    cin >> N >> Q;
    vector<char> s(N+1,' ');
    for (int i = 1; i <= N; i++) {
        cin >> s[i];
    }
    vector<pair<int,int>> query(Q+1);
    for (int i = 1; i <= Q; i++) {
        cin >> query[i].first >> query[i].second;
    }
    //预处理26字母计数
    vector<vector<int>> presum (N+1,vector<int> (26,0)); // presum[i][j]表示i位置j字符的数量和
    for (int i = 1; i <= N; i++) {
        presum[i] = presum[i-1];
        presum[i][s[i] - 'a']++;
    }
    //预处理endSame，重复字符的右端点
    vector<int> endSame(N + 1);
    for (int p = N; p >= 1; p--) {
        endSame[p] = p;
        if (p < N && s[p] == s[p + 1]) {
            endSame[p] = endSame[p + 1];
        }
    }
    //预处理pos表示每个字符出现的每个位置
    vector<vector<int>> pos(26,vector<int> {});
    for (int i = 1; i <= N; i++) {
        pos[s[i] - 'a'].push_back(i);
    }
    //分别处理每一个区间
    for (int q = 1; q <= Q; q++) {
        int l = query[q].first;
        int r = query[q].second;
        vector<int> times(26,0);
        for (int x = 0; x < 26; x++) {
            times[x] = presum[r][x] - presum[l-1][x];
        }
        //对于每一个大于等于两次的字符，尝试作为c，并维护区间内的面积最大值
        long long max_area = -1;
        for (int x = 0; x < 26; x++) {
            if (times[x] < 2) {continue;}
            char c = x + 'a';
            

            //寻找i
            int i,j,k;
            i = -1;
            j = -1;
            k = -1;
            if (s[l] != c) {i = l;}
            else {i = endSame[l] + 1;}
            if (i > r-2) {continue;};
            //二分查找k
            int fl = 0;
            int fr = pos[x].size();
            int fm;
            while (fl + 1 != fr) {
                fm = (fl + fr) / 2;
                if (pos[x][fm] > r) {
                    fr = fm;
                }else {
                    fl = fm;
                }
            }
            k = pos[x][fl];
            int kp = fl;
            //二分查找j
            fl = 0;
            fr = kp + 1;
            int middle = (i+k)/2;
            while (fl + 1 != fr) {
                fm = (fl + fr) / 2;
                if (pos[x][fm] > middle) {
                    fr = fm;
                } else {
                    fl = fm;
                }
            }

            int j1 = pos[x][fr];
            int j2 = pos[x][fl];
            if ((! (i < j1 && j1 < k)) && (! (i < j2 && j2 < k))) {continue;}
            if ((! (i < j1 && j1 < k))) {j1 = j2;}
            if ((! (i < j2 && j2 < k))) {j2 = j1;}
            max_area = max(max(1LL * (j1 - i) * (k - j1), 1LL * (j2 - i) * (k - j2)), max_area);
        }
        cout << max_area << '\n';
    }
    return 0;
}