#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <set>
using namespace std;
int main() {
    unordered_map<long long,vector<long long>> appeared;
    vector<long long> nums;
    vector<long long> distinct;
    set<long long> my_set;
    long long different_char_count, double_count, N, num, i, times, second_last_appear, ans;
    nums = {};
    distinct = {0};
    ans = 0;
    cin >> N;
    for (i = 0; i < N; i++) {
        cin >> num;
        nums.push_back(num);
        if (appeared.find(num) == appeared.end()) {
            //初始化一个记录
            appeared[num].push_back(0);
            appeared[num].push_back(i);//这个位置用于存放最后一次出现的索引
            appeared[num].push_back(-1);//存放倒数第二次出现的索引
            //更新distinct
            distinct.push_back(distinct[distinct.size() - 1] + 1);
        } else {
            distinct.push_back(distinct[distinct.size() - 1]);
        };
        appeared[num][0] += 1;
        appeared[num][2] = appeared[num][1];
        appeared[num][1] = i;
    };
    //去掉先导0
    distinct.erase(distinct.begin());
    for (const auto& [key, value] : appeared) {
        times = value[0];
        second_last_appear = value[2];
        if(times == 2) {
            //发现双字符，开始从倒数第二个出现位置向前去重
            ans += distinct[second_last_appear - 1];
        } else {
            if (times > 2) {
                //发现多字符，去重之外还要减1（和自己重复的那一项）
                ans += distinct[second_last_appear - 1] - 1;
            };
        };
    };
    cout << ans << '\n';
    return 0;
};