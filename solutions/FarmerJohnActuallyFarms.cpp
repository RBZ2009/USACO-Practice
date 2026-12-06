#include <iostream>
#include <vector>
using namespace std;
int main() {
    long long T;
    long long N;
    long long group_count;
    long long temp1, temp2, i, a, b, target_position, min_day, max_day, max_min_day, min_max_day, r1, r2, h1, h2;
    bool impossible;

    vector<long long> height;
    vector<long long> height2;
    vector<long long> rate;
    vector<long long> rate2;
    vector<long long> target;
    vector<long long> answers;

    cin >> T;
    answers = {};
    //分组处理
    for (group_count = 0; group_count < T; group_count++) {
        cin >> N;
        height = {};
        height2 = {};
        rate = {};
        rate2 = {};
        target = {};
        impossible = false;
        min_max_day = 10000000000000;
        max_min_day = 0;
        for (i = 0; i < N; i++) {
            height.push_back(0);
            height2.push_back(0);
            cin >> height[i];
        };
        for (i = 0; i < N; i++) {
            rate.push_back(0);
            rate2.push_back(0);
            cin >> rate[i];
        };
        for (i = 0; i < N; i++) {
            target.push_back(0);
            cin >> target[i];
        };


        //直接按照最终排名来排序
        for (i = 0; i < N; i++) {
            target_position = target[i];
            height2[target_position] = height[i];
            rate2[target_position] = rate[i];
        };
        
        //每一个元素和前一个元素进行比较并求出min和max
        for (i = 1; i < N; i++) {
            r1 = rate2[i - 1];
            r2 = rate2[i];
            h1 = height2[i - 1];
            h2 = height2[i];
            if (h2 < h1 && r1 > r2) {
                continue;
            }
            if (r1 - r2 > 0) {
                min_day = (h2 - h1) / (r1 - r2) + 1;
                max_min_day = max(min_day, max_min_day);
            } else {
                if (r1 - r2 == 0) {
                    if (h1 <= h2) {
                        impossible = true;
                        break;
                    };
                } else {
                    // r1 - r2 < 0的情况
                    max_day = (h2 - h1) / (r1 - r2);
                    if ( (h2 - h1) % (r1 - r2) == 0) {
                        max_day -= 1;
                    };
                    min_max_day = min(max_day, min_max_day);
                };
            };
        };
        if ((max_min_day <= min_max_day) && (! impossible)) {
            answers.push_back(max_min_day);
        } else {
            answers.push_back(-1);
        };
        if (impossible) {
            continue;
        };
    };
    for (i = 0; i < T; i++) {
        cout << answers[i] << '\n';
    };
    return 0;
};