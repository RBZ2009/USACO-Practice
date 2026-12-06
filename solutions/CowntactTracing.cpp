#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main() {
    int day, limit_day, n, i, max_infection, ans, min_source;
    vector<int> groups;
    string original;
    cin >> n;
    cin >> original;
    groups.push_back(0);
    limit_day = 10000000;
    ans = 0;
    // 收集连续1分组的长度
    for (i = 0; i < n; i++) {
        if (original[i] == '1') {
            groups[groups.size() - 1] += 1;
        } else {
            if (groups[(groups.size() - 1)] != 0) {
                groups.push_back(0);
            };
        };
    };
    
    //移除末尾的空分组
    if (groups[groups.size() - 1] == 0) {
        groups.pop_back();
    };

    //计算每一个分组的最大可能传播天数并寻找最小值（限制值）
    for (i = 0; i < groups.size(); i++) {
        if ((i == 0 && original[0] == '1') || (i == groups.size() - 1 && original[n - 1] == '1')) {
            day = (groups[i] - 1);
        } else {
            day = (groups[i] - 1) / 2;
        };
        limit_day = min(day, limit_day);
    };
max_infection = 2*limit_day + 1;
//计算每一个分组里面在给定limit_day的情况想至少需要多少个传染源
for (i = 0; i < groups.size(); i++) {
    min_source = groups[i] / max_infection;
    if (groups[i] % max_infection != 0) {
        min_source += 1;
    };
    ans += min_source;
};
cout << ans;
    return 0;
};