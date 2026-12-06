/*
注意到，答案等于两次差分后的绝对值和，故秒杀
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    int N = 0;
    cin >> N;
    vector<long long> num(N+1,0);
    vector<long long> d1(N+1,0);
    vector<long long> d2abs(N+1,0);
    long long sum = 0;
    for (int i = 1; i <= N; i++) {
        cin >> num[i];
    }
    for (int i = 1; i <= N; i++) {
        d1[i] = num[i] - num[i-1];
    }
    for (int i = 1; i <= N; i++) {
        d2abs[i] = abs(d1[i] - d1[i-1]);
        sum += d2abs[i];
    }
    cout << sum << '\n';
    return 0;
}