//最大的三个数字分别是A+B+C,B+C,A+C
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    long long A, B, C, ABC, BC, AC;
    vector<long long> nums(7,0L);
    for (int i = 0; i < 7 ;i++) {
        cin >> nums[i];
    }
    sort(nums.begin(), nums.end(), [](long long a,long long b) {return a > b;});
    ABC = nums[0];
    BC = nums[1];
    AC = nums[2];
    A = ABC - BC;
    B = ABC - AC;
    C = ABC - A - B;
    cout << A << ' ' << B << ' ' << C;
    return 0;
}