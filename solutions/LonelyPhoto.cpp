/*
可以发现以下性质：
1.对于三头牛的序列，必须是三头牛属于同一个品种才符合要求
2.只要有一个组符合要求，包含这个组的组必然也符合要求（这个组的扩展）
思路：
遍历原数组，用一个数组来存储每一个牛到左边同品种牛的距离和到右边同品种牛的距离
尝试让每一个牛孤独，这个牛孤独的照片的数量就等于孤独的牛品种和左边另外一个同品种牛的距离乘到右边相同品种牛的距离（从左边到右边中各选一个边界）
*/
#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main() {
    int N;
    cin >> N;
    string cows;
    cin >> cows;
    vector<int> left_dist(N,-1);
    vector<int> right_dist(N,-1);
    int G_previous_index = -1;
    int H_previous_index = -1;
    long long ans = 0LL;
    for (int i = 0; i < cows.length(); i++) {
        char c = cows[i];
        if (c == 'G') {
            if (G_previous_index == -1) {
                left_dist[i] = i + 1;
            } else {
                left_dist[i] = i - G_previous_index;
                right_dist[G_previous_index] = i - G_previous_index;
            }
            G_previous_index = i;
        } else {
            if (H_previous_index == -1) {
                left_dist[i] = i + 1; 
            } else {
                left_dist[i] = i - H_previous_index;
                right_dist[H_previous_index] = i - H_previous_index;
            }
            H_previous_index = i;
        }
    }
    //确保right_dist有效
    for (int i = 0; i < cows.length(); i++) {
        if (right_dist[i] == -1 ) {
            right_dist[i] = cows.length() - i;
        }
    }
    for (int i = 0; i < cows.length(); i++) {
        if (left_dist[i] == 1 && right_dist[i] == 1) {continue;} // 两边都是相同品种不可能孤独
        ans += 1LL * left_dist[i] * right_dist[i];
        ans -= 3;//去掉只选自己，和向左选2和向右选2的情况
        if (left_dist[i] == 1 || right_dist[i] == 1) {ans++;} //在一边无法探索的情况下要把多扣除的加回去

    }
    cout << ans;

    return 0;
}